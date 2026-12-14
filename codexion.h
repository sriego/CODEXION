/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:49:12 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:49:12 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <string.h>

typedef enum SCHEDULER
{
	FIFO,
	EDF
}	t_SCHEDULER;

typedef struct s_config
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			compiles_required;
	int			dongle_cooldown;
	t_SCHEDULER	scheduler;
}	t_config;

typedef struct s_dongle
{
	pthread_mutex_t	dongle_lock;
	pthread_cond_t	cond;
	size_t			avaliable_at;
	int				size;
	struct s_coder	*waiting[2];
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				compiles_done;
	int				is_death;
	size_t			start_time;
	size_t			start_compiling;
	t_config		config;
	pthread_t		thread;
	pthread_mutex_t	check_death;
	pthread_mutex_t	*terminal_lock;
	t_dongle		*left;
	t_dongle		*right;
}	t_coder;

typedef struct s_monitor
{
	pthread_t	thread;
	t_coder		*coders;
}	t_monitor;

//parser.c
int		check_errors(t_config *config, char **argv);

//initialize.c
int		init_monitor(t_monitor *monitor, t_config config);

//utils.c
size_t	get_current_time(void);
void	let_go_dongle(t_dongle *let_go_dongle, t_coder *coder);
void	let_go_coders(t_coder *coders);
void	print_msg(char *msg, t_coder *coder);
void	ft_usleep(size_t time_to_sleep, t_coder *coder);

//queue.c
void	add_queue(t_dongle *dongle, t_coder *coder);
void	delete_queue(t_dongle *dongle, t_coder *coder);

//program_routine.c
void	*program_routine(void *p_coder);

//monitor.c
void	*monitorize(void *p_monitor);

#endif