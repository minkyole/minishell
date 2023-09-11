/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:38:35 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/11 17:01:36 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"
void	pipex_init(t_pipex *pipex, char **argv, t_linked_list *cmd_list)
{
	pipex->num = -1;
	pipex->argv = argv;
	pipex->pipe_num = cmd_list->command_num - 1;
	pipex->here_doc = 0;
	pipex->if_builtin = 0;
}

int	cmd_start(char **argv, char **env, t_linked_list *cmd_list, t_linked_list *env_list, t_linked_list *export_list)
{
	t_pipex	pipex;
	pid_t	*pid_arr;

	pipex_init(&pipex, argv, cmd_list);
	init_pipe(&pipex);
	// if (ft_strncmp(argv[1], "<<", 2) == 0)
	// 	here_doc_input(&pipex);
	pid_arr = malloc(sizeof(pid_t) * (pipex.pipe_num + 1));
	while (++pipex.num <= pipex.pipe_num)
	{
		pid_arr[pipex.num] = fork();
		if (pid_arr[pipex.num] == -1)
			error(0, NULL);
		if (pid_arr[pipex.num] == 0)
			fork_process(&pipex, env, cmd_list, env_list, export_list);
	}
	close_pipe(&pipex, -1);
	pipex.num = -1;
	while (++pipex.num <= pipex.pipe_num)
		waitpid(pid_arr[pipex.num], &exit_status, WUNTRACED);
	//free(pid_arr);
	if (exit_status == 256)
		exit_status = 1;
	if (exit_status == 32512)
		exit_status = 127;
	free_pipe(&pipex);
	return (0);
}
