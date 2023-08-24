# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/31 17:14:44 by minkyole          #+#    #+#              #
#    Updated: 2023/08/24 16:16:30 by minjeon2         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = minishell
LIBFT = ./libft/libft.a
LIBFT_DIR = libft
READLINE = readline
READLINE_DIR = readline/lib
READLINE_HEADER = readline/include
SRCS = main.c
OBJS = $(SRCS:.c=.o)

.PHONY : clean fclean re all bonus

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) -l$(READLINE) -L$(READLINE_DIR) -I$(READLINE_HEADER) -I$(LIBFT_DIR) $^ -o $@
	@echo "\033[0;33m⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣖\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⡿⠁⠀⠙⣿⠙⣿⠋⣍⠻⡉⢉⣏⠉⣹⠉⠉⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣷⣀⠀⣠⣿⣤⣭⣤⣋⣴⣧⣼⣿⣤⣿⣤⣭⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⠉⠉⠉⠉⠙⠛⠛⠛⠛⠛⠛⢻⣿⣿⣿⣿⣷⠈⠉⢻⣿⣿⣷⠉⠉⢩⠉⠉⢻⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⠀⠀⢸⣿⣿⣿⣿⣿⣿⡇⠀⠀⣿⣿⣿⠿⠃⢀⣄⠈⠻⠿⢿⠀⠀⢸⠀⠀⢸⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣧⣀⣀⣉⣉⠉⠉⣉⣉⣁⣀⣀⣿⣟⠒⠒⠚⠛⠛⠛⠒⠒⢻⠀⠀⢸⠀⠀⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣏⠉⠉⠉⠙⠛⠋⠀⠀⠙⠛⠛⠛⠋⠉⢻⣿⣿⣿⠀⠀⣎⣉⣉⣉⠀⠀⢸⠀⠀⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⡿⠛⠋⠉⣉⣉⠉⠙⠛⢿⣿⣿⣿⣿⣿⡟⠒⠒⠛⠛⠛⠛⠂⠐⠛⠳⠶⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⡏⠀⠀⢰⣿⣿⣿⣿⡄⠀⠀⢹⣿⣿⣿⣿⣏⠉⠉⠉⠉⠉⠉⠙⠛⣛⣀⣀⣸⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣧⡀⠀⠘⠿⣿⡿⠟⠁⠀⢀⣼⣿⣿⣿⣿⣿⡀⠀⠘⠿⠿⣿⣿⠿⠿⠿⠛⣫⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⣿⣷⣶⣤⣤⣤⣤⣶⣾⣿⣿⣿⣿⣿⣿⣿⣷⣦⣄⣀⣀⣀⣀⣤⣤⣶⣾⣿⣿⣿⣿⣿⠀\n⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n⣿⣿⡿⠿⠿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠿⠿⠿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠛⠀\n⠀⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⠉⠙⠛⠛⠛⠛⠛⠛⠉⠉⠉⠀⠀⠀⠀⠀\n\033[0m\n"
	@echo "\033[0;34m                    minjeon2 minkyole\n\033[0m"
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
	$(CC) $(CFLAGS) -I$(READLINE_HEADER) -I$(LIBFT_DIR) -c $^ -o $@

$(LIBFT):
	make -C $(LIBFT_DIR) all

all: $(NAME)