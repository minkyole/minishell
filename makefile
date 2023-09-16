# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/31 17:14:44 by minkyole          #+#    #+#              #
#    Updated: 2023/09/14 21:40:01 by minjeon2         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -g3
NAME = minishell
LIBFT = ./libft/libft.a
LIBFT_DIR = libft
READLINE = readline
READLINE_DIR = readline_minjeon
READLINE_minkyole = readline_minkyole
READLINE_minjeon = readline_minjeon
READLINE_LIB = /lib
READLINE_HEADER = /include
SRCS = utils_3.c main.c circular_doubly_linked_list_1.c circular_doubly_linked_list_2.c utils.c input_parser.c input_parser_2.c pipex.c utils_2.c builtin_excuting_manager_1.c \
pipex_util.c pipex_util2.c pipex_util3.c fork.c builtin_command_1.c environ_manager.c builtin_command_2.c execve.c parser_expend.c builtin_command_3.c circular_doubly_linked_list_3.c \
builtin_excuting_manager_2.c heredoc_excuting_manager.c type_branding.c environ_manager_2.c parser_cut.c parser_cut2.c parser_expend2.c type_branding2.c utils_3.c circular_doubly_linked_list_4.c \
utils_4.c parser_expend3.c
OBJS = $(SRCS:.c=.o)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -l$(READLINE) -L$(READLINE_DIR)$(READLINE_LIB) -I$(READLINE_DIR)$(READLINE_HEADER) -I$(LIBFT_DIR) $^ -o $@
	@echo "\033[0;33m⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣖\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⡿⠁⠀⠙⣿⠙⣿⠋⣍⠻⡉⢉⣏⠉⣹⠉⠉⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣷⣀⠀⣠⣿⣤⣭⣤⣋⣴⣧⣼⣿⣤⣿⣤⣭⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⠉⠉⠉⠉⠙⠛⠛⠛⠛⠛⠛⢻⣿⣿⣿⣿⣷⠈⠉⢻⣿⣿⣷⠉⠉⢩⠉⠉⢻⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⠀⠀⢸⣿⣿⣿⣿⣿⣿⡇⠀⠀⣿⣿⣿⠿⠃⢀⣄⠈⠻⠿⢿⠀⠀⢸⠀⠀⢸⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣧⣀⣀⣉⣉⠉⠉⣉⣉⣁⣀⣀⣿⣟⠒⠒⠚⠛⠛⠛⠒⠒⢻⠀⠀⢸⠀⠀⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣏⠉⠉⠉⠙⠛⠋⠀⠀⠙⠛⠛⠛⠋⠉⢻⣿⣿⣿⠀⠀⣎⣉⣉⣉⠀⠀⢸⠀⠀⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⡿⠛⠋⠉⣉⣉⠉⠙⠛⢿⣿⣿⣿⣿⣿⡟⠒⠒⠛⠛⠛⠛⠂⠐⠛⠳⠶⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⡏⠀⠀⢰⣿⣿⣿⣿⡄⠀⠀⢹⣿⣿⣿⣿⣏⠉⠉⠉⠉⠉⠉⠙⠛⣛⣀⣀⣸⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣧⡀⠀⠘⠿⣿⡿⠟⠁⠀⢀⣼⣿⣿⣿⣿⣿⡀⠀⠘⠿⠿⣿⣿⠿⠿⠿⠛⣫⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⣿⣷⣶⣤⣤⣤⣤⣶⣾⣿⣿⣿⣿⣿⣿⣿⣷⣦⣄⣀⣀⣀⣀⣤⣤⣶⣾⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⡿⠿⠿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠿⠿⠿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠛⠀\n⠀⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⠉⠙⠛⠛⠛⠛⠛⠛⠉⠉⠉⠀⠀⠀⠀⠀\n\033[0m\n"
	@echo "\033[0;34m                    minjeon2 minkyole\n\033[0m"

minkyole:
	@$(MAKE) READLINE_DIR=$(READLINE_minkyole) all

clean:
	rm -f $(OBJS)
	make -C $(LIBFT_DIR) fclean

fclean:
	$(MAKE) clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

%.o: %.c
	$(CC) $(CFLAGS) -I$(READLINE_DIR)$(READLINE_HEADER) -I$(LIBFT_DIR) -c $^ -o $@

$(LIBFT):
	make -C $(LIBFT_DIR) all

all: $(NAME)