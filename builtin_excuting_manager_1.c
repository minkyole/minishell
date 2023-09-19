/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_excuting_manager_1.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 22:05:29 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:14 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

int	return_builtin_num(t_node *curr_cmd)
{
	while (curr_cmd->type != COMMAND && curr_cmd->type != BUILTIN)
		curr_cmd = curr_cmd->next;
	if (!ft_strncmp(curr_cmd -> item, "echo", 5))
		return (1);
	else if (!ft_strncmp(curr_cmd -> item, "pwd", 4))
		return (2);
	else if (!ft_strncmp(curr_cmd -> item, "exit", 5))
		return (3);
	else if (!ft_strncmp(curr_cmd -> item, "export", 7))
		return (4);
	else if (!ft_strncmp(curr_cmd -> item, "env", 4))
		return (5);
	else if (!ft_strncmp(curr_cmd -> item, "unset", 6))
		return (6);
	else if (!ft_strncmp(curr_cmd -> item, "cd", 3))
		return (7);
	return (0);
}

int	check_builtin(t_linked_list *cmd_list)
{
	t_node	*curr_cmd;

	curr_cmd = cmd_list -> head -> next;
	while (cmd_list -> head != curr_cmd)
	{
		if (curr_cmd -> type == BUILTIN)
			return (return_builtin_num(curr_cmd));
		curr_cmd = curr_cmd -> next;
	}
	return (0);
}

void	bulitin_set_redirection(int flag, char *name)
{
	int	fd;

	if (flag == 1)
	{
		fd = open(name, O_RDONLY);
		if (fd == -1 || dup2(fd, STDIN) == -1)
			error(1, name);
	}
	else if (flag == 2)
	{
		fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1 || dup2(fd, STDOUT) == -1)
			error(1, name);
	}
	else if (flag == 3)
	{
		fd = open(name, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd == -1 || dup2(fd, STDOUT) == -1)
			error(1, name);
	}
}
