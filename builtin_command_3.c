/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_3.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/12 21:31:41 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:10 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	print_echo(int is_option_activated, t_linked_list *linked_list)
{
	t_node	*node;

	node = linked_list -> head -> next;
	while (node != linked_list -> head && node -> type != PIPE)
	{
		if (node -> next == linked_list -> head)
			printf("%s", node -> item);
		else
			printf("%s ", node -> item);
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	if (!is_option_activated)
		printf("\n");
}

int	ft_echo(t_linked_list *linked_list)
{
	int		is_option_activated;
	t_node	*node;

	node = linked_list -> head -> next;
	is_option_activated = 0;
	g_exit_status = 0;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "echo", 5))
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
		if (node -> type == ARGS && !ft_strncmp(node -> item, "-n", 3))
		{
			delete_first(linked_list);
			is_option_activated = 1;
		}
		print_echo(is_option_activated, linked_list);
	}
	return (g_exit_status);
}

int	ft_pwd(t_linked_list *linked_list)
{
	t_node	*node;
	char	cwd[1024];

	node = linked_list -> head -> next;
	g_exit_status = 0;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "pwd", 4))
	{
		node = node -> next;
		delete_first(linked_list);
	}
	while (!(node == linked_list -> head || node -> type == PIPE))
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	printf("%s\n", getcwd(cwd, sizeof (cwd)));
	return (g_exit_status);
}

int	is_only_include_alpha(char *inp, int is_export)
{
	int	i;

	i = 0;
	if (!ft_isalpha(*inp))
	{
		if (is_export)
			ft_putstr_fd("mongshell: export: \'", STDERR);
		else
			ft_putstr_fd("mongshell: unset: \'", STDERR);
		ft_putstr_fd(inp, STDERR);
		ft_putstr_fd("\': not a valid identifier\n", STDERR);
		g_exit_status = 1;
		return (0);
	}
	while (inp[++i])
	{
		if (!(ft_isdigit(inp[i]) || ft_isalpha(inp[i])))
		{
			check_middle(inp, i, is_export);
			return (0);
		}
	}
	return (1);
}
