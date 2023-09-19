/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:47:09 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 16:17:25 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

int	g_exit_status;

void	error(int flag, char *name)
{
	if (flag == 0)
	{
		ft_putstr_fd("mongshell: ", STDERR);
		perror (NULL);
		g_exit_status = 1;
		exit (g_exit_status);
	}
	else
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(name, STDERR);
		ft_putstr_fd(": ", STDERR);
		perror (NULL);
		g_exit_status = 1;
		exit (g_exit_status);
	}
}

void	set_redirection(t_pipex *pipex, int flag, char *name)
{
	if (flag == 1)
	{
		pipex->infile = open(name, O_RDONLY);
		if (pipex->infile == -1)
			error(1, name);
		if (dup2(pipex->infile, STDIN) == -1)
			error (0, NULL);
	}
	else if (flag == 2)
	{
		pipex->outfile = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (pipex->outfile == -1)
			error(4, name);
		if (dup2(pipex->outfile, STDOUT) == -1)
			error (0, NULL);
	}
	else if (flag == 3)
	{
		pipex->outfile = open(name, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (pipex->outfile == -1)
			error(4, name);
		if (dup2(pipex->outfile, STDOUT) == -1)
			error (0, NULL);
	}
}

int	check_path(t_pipex *pipex)
{
	int	i;
	int	j;

	i = 0;
	if (pipex->env == NULL)
		return (-1);
	while (pipex->env[i])
	{
		j = 0;
		if (ft_strlen(pipex->env[i]) < 6)
			continue ;
		if (pipex->env[i][0] == 'P' && pipex->env[i][1] == 'A' && \
		pipex->env[i][2] == 'T' && pipex->env[i][3] == 'H' && \
		pipex->env[i][4] == '=')
		{
			pipex->path_vaild = 1;
			return (i);
		}
		i++;
	}
	pipex->path_vaild = 0;
	return (-1);
}

int	check_cmd_is_path(t_pipex *pipex)
{
	struct stat	file_info;

	if (!(ft_strncmp(pipex->cmd[0], "/", 1) == 0 || \
	ft_strncmp(pipex->cmd[0], "./", 2) == 0 || \
	ft_strncmp(pipex->cmd[0], "../", 3) == 0))
		return (0);
	if ((access(pipex->cmd[0], F_OK) != 0) || \
	(access(pipex->cmd[0], X_OK) != 0))
	{
		ft_putstr_fd(pipex->cmd[0], STDERR);
		ft_putstr_fd(": ", STDERR);
		perror(NULL);
		exit(1);
	}
	if (stat(pipex->cmd[0], &file_info) == 0 && S_ISDIR(file_info.st_mode))
	{
		ft_putstr_fd("mongshell: ", STDERR);
		ft_putstr_fd(pipex -> cmd[0], STDERR);
		ft_putstr_fd(": is a directory\n", STDERR);
		g_exit_status = 126;
		exit(126);
	}
	return (1);
}

char	*where_command_in_path(t_pipex *pipex)
{
	int		i;
	char	*path_temp;
	char	*path_temp2;

	i = 0;
	if (pipex->path_vaild == 0)
		return (check_command_is_invaild(pipex));
	if (check_cmd_is_path(pipex))
		return (pipex->cmd[0]);
	while (pipex->env[i])
	{
		path_temp = ft_strjoin(pipex->env[i], "/");
		if (path_temp == NULL)
			error(0, NULL);
		path_temp2 = ft_strjoin(path_temp, pipex->cmd[0]);
		if (path_temp2 == NULL)
			error(0, NULL);
		free(path_temp);
		if (access(path_temp2, F_OK) == 0)
			return (path_temp2);
		free(path_temp2);
		i++;
	}
	return (NULL);
}
