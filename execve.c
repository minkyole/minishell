/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execve.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/11 18:12:18 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/11 18:12:19 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execve_start_only_one(t_pipex *pipex, char **env, \
t_linked_list *cmd_list)
{
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(exit_status = 127);
	}
	find_redirection(cmd_list, pipex);
	execve(pipex->path, pipex->cmd, env);
	exit_status = 126;
	error(0, NULL);
}

void	execve_start_first(t_pipex *pipex, char **env, t_linked_list *list[3])
{
	close_pipe(pipex, pipex->num);
	if (pipex->if_builtin == 0)
	{
		pipex->path = where_command_in_path(pipex);
		if (pipex->path == NULL)
		{
			ft_putstr_fd("mongshell: ", STDERR);
			ft_putstr_fd(pipex->cmd[0], STDERR);
			ft_putstr_fd(": command not found\n", STDERR);
			exit(exit_status = 127);
		}
	}
	if (dup2(pipex->fildes[pipex->num][WRITE], STDOUT) == -1)
		error(0, NULL);
	close(pipex->fildes[pipex->num][WRITE]);
	find_redirection(list[CMD_LIST], pipex);
	if (pipex->if_builtin)
	{
		start_builtin(list[CMD_LIST], list[ENV_LIST], list[EXPORT_LIST], \
		pipex->if_builtin);
		exit (0);
	}
	execve(pipex->path, pipex->cmd, env);
	error(0, NULL);
}

void	execve_start_last(t_pipex *pipex, char **env, t_linked_list *list[3])
{
	close_pipe(pipex, pipex->num);
	if (pipex->if_builtin == 0)
	{
		pipex->path = where_command_in_path(pipex);
		if (pipex->path == NULL)
		{
			ft_putstr_fd("mongshell: ", STDERR);
			ft_putstr_fd(pipex->cmd[0], STDERR);
			ft_putstr_fd(": command not found\n", STDERR);
			exit(exit_status = 127);
		}
	}
	if (dup2(pipex->fildes[pipex->num - 1][READ], STDIN) == -1)
		error(0, NULL);
	close(pipex->fildes[pipex->num - 1][READ]);
	find_redirection(list[CMD_LIST], pipex);
	if (pipex->if_builtin)
	{
		start_builtin(list[CMD_LIST], list[ENV_LIST], list[EXPORT_LIST], \
		pipex->if_builtin);
		exit (0);
	}
	execve(pipex->path, pipex->cmd, env);
	exit_status = 126;
	error(0, NULL);
}

void	execve_start_cmd(t_pipex *pipex, char **env, t_linked_list *list[3])
{
	close_pipe(pipex, pipex->num);
	if (pipex->if_builtin == 0)
	{
		pipex->path = where_command_in_path(pipex);
		if (pipex->path == NULL)
		{
			ft_putstr_fd("mongshell: ", STDERR);
			ft_putstr_fd(pipex->cmd[0], STDERR);
			ft_putstr_fd(": command not found\n", STDERR);
			exit(exit_status = 127);
		}
	}
	if (dup2(pipex->fildes[pipex->num - 1][READ], STDIN) == -1)
		error(0, NULL);
	if (dup2(pipex->fildes[pipex->num][WRITE], STDOUT) == -1)
		error(0, NULL);
	close(pipex->fildes[pipex->num][WRITE]);
	close(pipex->fildes[pipex->num - 1][READ]);
	find_redirection(list[CMD_LIST], pipex);
	if (pipex->if_builtin)
	{
		start_builtin(list[CMD_LIST], list[ENV_LIST], list[EXPORT_LIST], \
		pipex->if_builtin);
		exit (0);
	}
	execve(pipex->path, pipex->cmd, env);
	error(0, NULL);
}
