/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:38:35 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/01 20:34:04 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

void	here_doc_input(t_pipex *pipex)
{
	char	*buf;

	while (1)
	{
		ft_printf ("> ");
		buf = get_next_line(STDIN);
		if (buf == NULL)
			break ;
		if (ft_strncmp(pipex->argv[2], buf, \
		(unsigned int)ft_strlen(pipex->argv[2])) == 0 && \
		buf[ft_strlen(pipex->argv[2])] == '\n')
		{
			free(buf);
			break ;
		}
		ft_putstr_fd(buf, pipex->fildes[0][WRITE]);
		free(buf);
	}
	pipex->num = 0;
	pipex->here_doc = 1;
}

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

	pipex_init(&pipex, argv, cmd_list);
	init_pipe(&pipex);
	// if (ft_strncmp(argv[1], "<<", 2) == 0)
	// 	here_doc_input(&pipex);
	while (++pipex.num <= pipex.pipe_num)
	{
		pipex.pid2 = fork();
		if (pipex.pid2 == -1)
			error(0, NULL);
		if (pipex.pid2 == 0)
			fork_process(&pipex, env, cmd_list, env_list, export_list);
	}
	close_pipe(&pipex, -1);
	while (wait(&pipex.stat_loc) != -1)
		;
	free_pipe(&pipex);
	return (0);
}
