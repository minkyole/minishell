/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/12 19:51:00 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:07 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	print_cd_error_message(t_node *node)
{
	int				is_open_failed;
	struct stat		file_info;

	if (stat(node -> item, &file_info) == 0 && S_ISREG(file_info.st_mode))
	{
		ft_putstr_fd("mongshell: cd: ", STDERR);
		ft_putstr_fd(node -> item, STDERR);
		ft_putstr_fd(": Not a directory\n", STDERR);
		g_exit_status = 1;
	}
	else
	{
		is_open_failed = chdir(node -> item);
		if (is_open_failed == -1)
		{
			ft_putstr_fd("mongshell: cd: ", STDERR);
			ft_putstr_fd(node -> item, STDERR);
			ft_putstr_fd(": No such file or directory\n", STDERR);
			g_exit_status = 1;
		}
	}
}

int	ft_cd(t_linked_list *cmd_list, t_linked_list *env_list)
{
	t_node			*node;

	g_exit_status = 0;
	node = cmd_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "cd", 3))
		delete_first(cmd_list);
	node = cmd_list -> head -> next;
	if (node == cmd_list -> head)
	{
		if (!find_environ(env_list, "HOME", 0))
		{
			ft_putstr_fd("mongshell: cd: HOME not set\n", STDERR);
			g_exit_status = 1;
			return (g_exit_status);
		}
		chdir(find_environ(env_list, "HOME", 0));
		return (g_exit_status);
	}
	print_cd_error_message(node);
	delete_nodes(cmd_list);
	return (g_exit_status);
}

int	ft_env(t_linked_list *cmd_list, t_linked_list *env_list)
{
	t_node	*node;

	node = cmd_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "env", 4))
		delete_first(cmd_list);
	node = cmd_list -> head -> next;
	while (!(node == cmd_list -> head || node -> type == PIPE))
	{
		ft_putstr_fd("env: ", STDERR);
		ft_putstr_fd(node -> item, STDERR);
		ft_putstr_fd(": No such file or directory\n", STDERR);
		g_exit_status = 127;
		while (!(node == cmd_list -> head || node -> type == PIPE))
		{
			delete_first(cmd_list);
			node = cmd_list -> head -> next;
		}
		return (g_exit_status);
	}
	g_exit_status = 0;
	print_environ(env_list);
	return (g_exit_status);
}

int	ft_unset(t_linked_list *cmd_list, t_linked_list *env_list, \
t_linked_list *export_list)
{
	char	*target;
	t_node	*node;

	g_exit_status = 0;
	node = cmd_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "unset", 6))
		delete_first(cmd_list);
	node = cmd_list -> head -> next;
	while (!(node == cmd_list -> head || node -> type == PIPE))
	{
		target = find_environ(export_list, node -> item, 1);
		if (!node -> item || !is_only_include_alpha(node -> item, 0) || !target)
		{
			g_exit_status = 1;
			delete_first(cmd_list);
			node = cmd_list -> head -> next;
			continue ;
		}
		delete_environ(env_list, target);
		delete_environ(export_list, target);
		node = cmd_list -> head -> next;
	}
	return (g_exit_status);
}

int	ft_exit(t_linked_list *linked_list)
{
	t_node	*node;
	int		i;

	i = -1;
	delete_first(linked_list);
	node = linked_list -> head -> next;
	if (node -> type == ARGS)
	{
		if (node -> next -> type == ARGS)
		{
			delete_while_encounter_head(linked_list, node);
			return (g_exit_status);
		}
		while (node -> item[++i])
		{
			if (!ft_isdigit(node -> item[i]))
			{
				print_exit_error(node);
				exit (255);
			}
		}
		exit((int) ft_atoi(node -> item));
	}
	exit (g_exit_status);
}
