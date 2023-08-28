/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/24 16:04:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/28 16:02:11 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "libft.h"
# define BUILTIN 1
# define ARGS 2
# define ADDRESS 3
# define DOUBLE_QUOTE_STR 4
# define SINGLE_QUOTE_STR 5
# define PIPE 6
# define COMMAND 7
#include <termios.h>
#include <stdlib.h>

typedef struct s_node
{
	struct s_node	*next;
	struct s_node	*prev;
	char			*item;
	int				type;  //1 == command, 2 == option, 3 == address, 
	//4 == double quote str, 5 == single quote str, 6 = pipe, 7 == else
	char			*key;
}	t_node;

typedef struct s_linked_list
{
	t_node	*head;
	int		size;
}	t_linked_list;

t_linked_list	*make_new_list(void);
t_node	*make_new_node(char *item);
int	add_first(t_linked_list *list, t_node *new_node);
int	add_last(t_linked_list *list, t_node *new_node);
int	print_all(t_linked_list *list);
int	delete_last(t_linked_list *list);
int	delete_first(t_linked_list *list);
char	*get_first(t_linked_list *list);
char	*get_last(t_linked_list *list);
int	count_word(char *str);
t_linked_list    *parse_cmd(char **inp);
char *cut_character_single_quote(int *i, char *inp);
char *cut_charactor_double_quote(int *i, char *inp);
char *cut_charactor_space(char *inp, int start, int end);
void	free_two_dimension_array(char **str, int n);
char **cut_character_array(char *inp);
int brand_type(char *inp, int is_args);
void	mongshell_image_print(void);
int max(int a, int b);
int	ft_echo(t_linked_list *linked_list);
int	ft_pwd(t_linked_list *linked_list);
int ft_exit(t_linked_list *linked_list);
#endif
