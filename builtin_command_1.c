/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:14:33 by minjeon2          #+#    #+#             */
/*   Updated: 2023/08/28 16:43:42 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_echo(t_linked_list *linked_list)
{
	int		is_option_activated;
	int		exit_status;
	t_node	*node;

	node = linked_list -> head -> next;
	is_option_activated = 0;
	exit_status = 0;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "echo", 5))
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
		if (node -> type == ARGS && !ft_strncmp(node -> item, "-n", 3))
		{
			delete_first(linked_list);
			is_option_activated = 1;
		}
	}
	node = linked_list -> head -> next;
	while (node != linked_list -> head && node -> type != PIPE)
	{
		printf("%s ", node -> item);
		/*마지막에 공백 없앨 방법 생각*/
		node = node -> next;
		delete_first(linked_list);
	}
	if (!is_option_activated)
		printf("\n");
	return (exit_status);
}

int	ft_pwd(t_linked_list *linked_list)
{
	t_node	*node;
	char	cwd[1024];
	int		exit_status;
	node = linked_list -> head -> next;
	exit_status = 0;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "pwd", 4))
	{
		node = node -> next;
		delete_first(linked_list);
	}
	while (!(node == linked_list -> head || node -> type == PIPE))
		node = node -> next;
	printf("%s\n", getcwd(cwd, sizeof (cwd)));
	return (exit_status);
}

int ft_exit(t_linked_list *linked_list)
{
	t_node *node;
	int		i;

	i = 0;
	node = linked_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "exit", 5))
	{
		node = node -> next;
		delete_first(linked_list);
	}
	if (node -> type == ARGS)
	{
		while (node -> item[i])
		{
			if (!ft_isdigit(node -> item[i]))
			{
				printf("numeric argument required !");
				exit (1);
			}
			i++;
		}
		exit((int) node -> item[i]);
	}
	exit (0);
}