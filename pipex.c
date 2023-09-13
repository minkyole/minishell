/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:38:35 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/12 21:49:12 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

void	pipex_init(t_pipex *pipex, char **argv, \
t_linked_list *cmd_list, pid_t **pid_arr)
{
	pipex->num = -1;
	pipex->argv = argv;
	pipex->pipe_num = cmd_list->command_num - 1;
	pipex->here_doc = 0;
	pipex->if_builtin = 0;
	init_pipe(pipex);
	*pid_arr = malloc(sizeof(pid_t) * (pipex->pipe_num + 1));
}

void	cmd_start(char **argv, t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list)
{
	t_pipex			pipex;
	pid_t			*pid_arr;
	char			**env;
	t_linked_list	*list[3];

	list[CMD_LIST] = cmd_list;
	list[ENV_LIST] = env_list;
	list[EXPORT_LIST] = export_list;
	env = convert_linked_list_to_array(env_list);
	pipex_init(&pipex, argv, cmd_list, &pid_arr);
	while (++pipex.num <= pipex.pipe_num)
	{
		pid_arr[pipex.num] = fork();
		if (pid_arr[pipex.num] == -1)
			error(0, NULL);
		if (pid_arr[pipex.num] == 0)
			fork_process(&pipex, env, list);
	}
	pipex.num = -1;
	close_pipe(&pipex, -1);
	while (++pipex.num <= pipex.pipe_num)
		waitpid(pid_arr[pipex.num], &g_exit_status, WUNTRACED);
	g_exit_status = WEXITSTATUS(g_exit_status);
	free(pid_arr);
	free_pipe(&pipex);
	free_two_dimension_array(env, env_list -> size);
}
