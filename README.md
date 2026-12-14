*This project has been created as part of the 42 curriculum by sriego-d.*

# Codexion

## Description

**Codexion** is a concurrency project written in C with POSIX threads. It is a variation of the classic *Dining Philosophers* problem: several coders sit in a circle, and between each pair of neighbours there is a single USB **dongle**. To compile, a coder needs **two dongles** (the one on its left and the one on its right). After compiling, the coder debugs, then refactors, and starts over.

Every coder must start compiling before `time_to_burnout` milliseconds have passed since the start of its last compile (or since the beginning of the simulation). Otherwise it **burns out** and the simulation stops. The simulation also stops when every coder has compiled at least `number_of_compiles_required` times.

The goal is to design a solution that is free of:

- **Deadlocks** (circular wait between dongles),
- **Starvation** (a coder that never gets its dongles),
- **Data races** (shared state accessed without synchronization),
- **Garbled logs** (messages from different threads mixed on the terminal),

while detecting burnouts as precisely as possible.

### Overview of the implementation

| File | Role |
|---|---|
| `main.c` | Entry point: parses arguments, launches the simulation, frees resources. |
| `parser.c` | Validates arguments (only non-negative digits, valid scheduler) and fills `t_config`. |
| `initialize.c` | Allocates coders and dongles, creates the monitor thread and one thread per coder, joins them. |
| `program_routine.c` | Life cycle of a coder: take dongles → compile → debug → refactor. |
| `queue.c` | Per-dongle waiting queue (FIFO or EDF ordering). |
| `monitor.c` | Monitor thread: detects burnout and end of the simulation. |
| `utils.c` | Time helpers, dongle release, thread-safe logging, interruptible sleep, cleanup. |
| `codexion.h` | Structures and prototypes. |

Main data structures:

- `t_config`: parsed parameters (number of coders, timings, cooldown, scheduler).
- `t_dongle`: mutex, condition variable, `avaliable_at` timestamp (cooldown) and a waiting queue of size 2 (a dongle is only shared by two neighbouring coders).
- `t_coder`: id, counters, timestamps, its own `check_death` mutex, pointers to its left/right dongles and to the shared terminal mutex.
- `t_monitor`: monitor thread and pointer to the array of coders.

## Instructions

### Requirements

- A Linux/Unix system with `cc`/`gcc` and `make`
- POSIX threads (`libpthread`)

### Compilation

```bash
make        # builds the ./codexion executable
make clean  # removes object files
make fclean # removes object files and the executable
make re     # fclean + make
```

### Execution

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (and of dongles). Must be ≥ 1. |
| `time_to_burnout` | Milliseconds a coder can live without starting a new compile. |
| `time_to_compile` | Duration of a compile (ms). The coder holds both dongles during this time. |
| `time_to_debug` | Duration of the debug phase (ms). |
| `time_to_refactor` | Duration of the refactor phase (ms). |
| `number_of_compiles_required` | Compiles each coder must complete for the simulation to end successfully. |
| `dongle_cooldown` | Milliseconds a dongle stays unavailable after being released. |
| `scheduler` | `fifo` or `edf` (Earliest Deadline First). |

All numeric arguments must be non-negative integers. Any invalid input prints `ERROR` on `stderr` and exits with status `1`.

### Usage examples

```bash
./codexion 5 800 200 100 100 5 50 fifo
./codexion 5 800 200 100 100 5 50 edf
./codexion 1 800 200 100 100 5 50 fifo   # a single coder can never compile → burns out
```

### Output format

Every line is `timestamp_in_ms coder_id message`:

```
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
200 1 is debbugging
300 1 is refractoring
...
812 3 burned out
```

## Blocking cases handled

### Deadlock prevention (Coffman's conditions)

A deadlock requires the four Coffman conditions at once: mutual exclusion, hold and wait, no preemption and circular wait. Mutual exclusion and no preemption are inherent to the problem (a dongle is used by one coder at a time and cannot be taken away). The solution breaks the other two:

- **Circular wait is broken** with an asymmetric acquisition order: coders with an **odd id take the right dongle first**, coders with an **even id take the left dongle first**. Because neighbours do not all reach for the same side first, the cycle "everybody holds one dongle and waits for the next" cannot close.
- **Hold and wait is mitigated**: if a coder cannot obtain its second dongle (because the simulation is ending), it releases the first one instead of keeping it.

### Starvation prevention

Each dongle has a small waiting queue (size 2, because only two coders can ever compete for the same dongle). The order in which waiting coders are served depends on the scheduler:

- **FIFO**: coders are served in arrival order.
- **EDF (Earliest Deadline First)**: the coder whose burnout deadline (`start_compiling + time_to_burnout`) is the closest is served first. Ties are broken by the lowest coder id.

This favours the coders closest to burning out, reducing the chance that one of them starves.

### Cooldown handling

When a dongle is released, `let_go_dongle` stores `avaliable_at = now + dongle_cooldown`. A coder that wants the dongle checks this timestamp and, while the cooldown has not elapsed, sleeps on the dongle's condition variable with `pthread_cond_timedwait` using `avaliable_at` as the absolute wake-up time, instead of busy-waiting.

### Precise burnout detection

A dedicated **monitor thread** continuously checks, for every coder, whether `start_compiling + time_to_burnout` is already in the past. Time is measured in milliseconds with `gettimeofday`. When a burnout is detected:

1. All coders are flagged as dead (`is_death = 1`), so no further messages are printed and sleeps are skipped.
2. The `burned out` message is printed under the terminal mutex.

The monitor also stops the simulation when every coder has reached `number_of_compiles_required`.

### Single coder case

With one coder there is only one dongle, so a second dongle can never be acquired. The coder takes its only dongle, waits `time_to_burnout` and the monitor reports the burnout, avoiding a permanent block.

### Log serialization

All output goes through `print_msg`, which:

1. Checks the coder's `is_death` flag (so nothing is printed after a burnout is declared),
2. Locks the shared `terminal_lock` mutex,
3. Prints the whole line with a single `printf`,
4. Unlocks the mutex.

Because the whole line is printed while holding the mutex, lines from different threads never interleave.

## Thread synchronization mechanisms

### `pthread_mutex_t`

| Mutex | Protects | Used by |
|---|---|---|
| `dongle_lock` (one per dongle) | Ownership of the dongle and its queue (`waiting`, `size`, `avaliable_at`). Locked when a coder takes the dongle and unlocked in `let_go_dongle`, so holding the mutex means holding the dongle. | Coders |
| `check_death` (one per coder) | The coder's `is_death` and `compiles_done` fields. | Coder and monitor |
| `terminal_lock` (shared) | The standard output, so that log lines are atomic. | Coders and monitor |

### `pthread_cond_t`

Each dongle has a condition variable. A coder waiting for a dongle uses `pthread_cond_timedwait` on it (with the dongle's cooldown timestamp as deadline), and `let_go_dongle` calls `pthread_cond_broadcast` when the dongle is released so waiting coders re-evaluate their condition. Using a timed wait means a coder wakes up when the cooldown ends even if no broadcast arrives.

### Preventing race conditions

- **Death flag**: `is_death` is only read or written while holding the coder's `check_death` mutex. The monitor sets it for all coders at once (`set_deaths`); coders check it before printing, before sleeping (`ft_usleep`) and inside the dongle wait loop, so they stop promptly.
- **Compile counter**: `compiles_done` is incremented by the coder under `check_death` and read by the monitor under the same mutex, so the monitor never reads a half-updated value.
- **Dongle state**: the queue and cooldown timestamp are only modified while holding `dongle_lock`.
- **Log output**: protected by `terminal_lock`; the death check happens *before* locking the terminal to avoid printing after a burnout.

### Coder ↔ monitor communication

Communication is done exclusively through shared state protected by mutexes, never with unsynchronized variables:

- Coders → monitor: `compiles_done` (progress) and `start_compiling` (deadline reference).
- Monitor → coders: the `is_death` flag, which makes every coder leave its loop, skip its sleeps and abandon dongle waits.

The main thread then joins all coder threads and the monitor thread before destroying every mutex and condition variable and freeing the memory, so no thread uses a resource after it has been destroyed.

## Resources

### References

- [POSIX Threads Programming (LLNL)](https://hpc-tutorials.llnl.gov/posix/)
- `man pthread_create`, `man pthread_mutex_lock`, `man pthread_cond_wait`, `man pthread_cond_timedwait`, `man gettimeofday`
- [Dining philosophers problem (Wikipedia)](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Coffman conditions (Wikipedia)](https://en.wikipedia.org/wiki/Deadlock_(computer_science)#Necessary_conditions)
- [Earliest deadline first scheduling (Wikipedia)](https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling)
- [Helgrind: a thread error detector (Valgrind manual)](https://valgrind.org/docs/manual/hg-manual.html)

### Use of AI

AI (Claude) was used as a support tool for:

- Breaking the subject down into tasks and understanding the concurrency concepts (deadlock, starvation, condition variables).
- Writing and structuring this `README.md`.

<!-- Adjust this section so it reflects exactly how you used AI in your project. -->
All the code was reviewed, understood and tested by the author(s).
