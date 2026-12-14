# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sriego-d <sriego-d@42studentmadrid.fr>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/13 10:19:11 by sriego-d          #+#    #+#              #
#    Updated: 2025/10/13 10:19:13 by sriego-d         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Werror -Wextra -pthread

NAME = codexion
SRC = main.c 	parser.c 			initialize.c \
	  utils.c   program_routine.c   monitor.c \
	  queue.c

OBJ = $(SRC:.c=.o)

INCLUDE = .h

RM = rm -f

GREEN = \033[92m
YELLOW = \033[93m
RED = \033[38;5;196m
BLUE   = \033[34m
PINK    = \033[38;5;213m
HOT_PINK= \033[38;5;198m
PURPLE = \033[35m
RESET = \033[0m

define ANIMATION
	i=1; \
	while [ "$$i" -le 4 ]; do \
		printf "\r$(YELLOW)[OK] $(YELLOW)$(1)$(RESET)"; \
		sleep 0.03; \
		printf "\r$(YELLOW)[KO] $(YELLOW)$(1)$(RESET)"; \
		sleep 0.03; \
		i=`expr $$i + 1`; \
	done; \
	printf "\r${GREEN}[OK]${RESET} $(1)";
endef

define ANIMATION_REMOVE
	i=1; \
	while [ "$$i" -le 4 ]; do \
		printf "\r$(RED)[OK] $(YELLOW)$(1)$(RESET)"; \
		sleep 0.05; \
		printf "\r$(RED)[KO] $(YELLOW)$(1)$(RESET)"; \
		sleep 0.05; \
		i=`expr $$i + 1`; \
	done; \
	printf "\r${RED}[OK]${RESET} $(1)";
endef

$(NAME): banner $(OBJ)
	@echo "$(BLUE)[OK] $(NAME)$(RESET)"
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c
	@$(call ANIMATION,$<)
	@$(CC) $(CFLAGS) -c $< -o $@
	@printf "\r${GREEN}[OK]${RESET} $<\n";

banner:
	@echo "$(HOT_PINK)  ______   ______    _______   __________   ___  __    ______   .__   __. $(RESET)"
	@echo "$(PINK) /      | /  __  \\  |       \\ |   ____\\  \\ /  / |  |  /  __  \\  |  \\ |  |$(RESET)"
	@echo "$(PURPLE)|  ,----'|  |  |  | |  .--.  ||  |__   \\  V  /  |  | |  |  |  | |   \\|  | $(RESET)"
	@echo "$(HOT_PINK)|  |     |  |  |  | |  |  |  ||   __|   >   <   |  | |  |  |  | |  . \`  | $(RESET)"
	@echo "$(PINK)|  \`----.|  \`--'  | |  '--'  ||  |____ /  .  \\  |  | |  \`--'  | |  |\\   | $(RESET)"
	@echo "$(PURPLE) \\______| \\______/  |_______/ |_______/__/ \\__\\ |__|  \\______/  |__| \\__| $(RESET)"
	@echo "\n"

all: $(NAME)

clean: banner
	@$(call ANIMATION_REMOVE,Cleaning objects)
	@$(RM) $(OBJ)
	@printf "\r${RED}[OK] Cleaning $(YELLOW)objects${RESET}\n";

fclean: clean
	@$(call ANIMATION_REMOVE,Removing $(NAME))
	@$(RM) $(NAME)
	@printf "\r${RED}[OK] Removing ${BLUE}$(NAME)${RESET}\n";

re: fclean all

.PHONY: all clean fclean re
