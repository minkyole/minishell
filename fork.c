/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:46:40 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/22 22:46:43 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"
#include <sys/wait.h>

int	execve_start_only_one(t_pipex *pipex, char **env)
{
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

int	execve_start_first(t_pipex *pipex, char **env)
{
	// init_pipex(pipex, 1);
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (dup2(pipex->fildes[pipex->num][WRITE], STDOUT) == -1)
		error(0, NULL);
	// if (dup2(pipex->infile, STDIN) == -1)
	// 	error(0, NULL);
	close(pipex->fildes[pipex->num][WRITE]);
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

int	execve_start_last(t_pipex *pipex, char **env)
{
	// init_pipex(pipex, 2);
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (dup2(pipex->fildes[pipex->num - 1][READ], STDIN) == -1)
		error(0, NULL);
	// if (dup2(pipex->outfile, STDOUT) == -1)
	// 	error(0, NULL);
	close(pipex->fildes[pipex->num - 1][READ]);
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

int	execve_start_cmd(t_pipex *pipex, char **env)
{
	close_pipe(pipex, pipex->num);
	pipex->path = where_command_in_path(pipex);
	if (pipex->path == NULL)
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": command not found\n", STDERR);
		exit(1);
	}
	if (dup2(pipex->fildes[pipex->num - 1][READ], STDIN) == -1)
		error(0, NULL);
	if (dup2(pipex->fildes[pipex->num][WRITE], STDOUT) == -1)
		error(0, NULL);
	close(pipex->fildes[pipex->num][WRITE]);
	close(pipex->fildes[pipex->num - 1][READ]);
	if (execve(pipex->path, pipex->cmd, env) == -1)
		error(0, NULL);
	return (0);
}

char **cmd_list_change_array(t_linked_list *cmd_list, t_pipex *pipex)
{
	int i;
	t_node *temp;
	t_node *temp2;
	char **return_arr;
	int	j;

	i = 0;
	j = -1;
	temp = cmd_list->head;
	while (1)
	{
		if (temp->type == COMMAND || temp->type == BUILTIN)
		{
			++i;
			if (pipex->num + 1 <= i)
				break ;
		}
		if (temp->next == cmd_list->head)
			return (NULL);
		temp = temp->next;
	}
	temp2 = temp;
	i = 1; 
	while (temp2->next != cmd_list -> head && \
	(temp2->next->type != 1 && temp2->next->type != 7 && temp2->next->type != 6))
	{
		temp2 = temp2->next;
		i++;
	}
	return_arr = malloc((i + 1) * sizeof(char *));
	while (++j < i)
	{
		return_arr[j] = ft_strdup(temp->item);
		temp = temp->next;
	}
	return_arr[j] = NULL;
	return (return_arr);
}

void	fork_process(t_pipex *pipex, char **env, t_linked_list *cmd_list)
{
	int	path_idx;

	pipex->cmd = cmd_list_change_array(cmd_list, pipex);
	if (pipex->cmd == NULL)
		error(0, NULL);
	pipex->env = env;
	path_idx = check_path(pipex);
	pipex->env = ft_split(&env[path_idx][5], ':');
	if (pipex->env == NULL)
		error(0, NULL);
	if (path_idx == -1)
		error(0, NULL);
	if (pipex->pipe_num == 0)
		execve_start_only_one(pipex, env);
	else if (pipex->num == 0)
		execve_start_first(pipex, env);
	else if (pipex->num == pipex->pipe_num)
		execve_start_last(pipex, env);
	else
		execve_start_cmd(pipex, env);
}
