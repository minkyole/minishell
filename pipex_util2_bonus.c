/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util2_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:47:00 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/04 21:40:54 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "libft.h"

void	close_pipe(t_pipex *pipex, int flag)
{
	int	i;

	i = -1;
	while (++i < pipex->pipe_num)
	{
		if (i == flag - 1)
		{
			if (close(pipex->fildes[i][WRITE]) == -1)
				error(0, NULL);
		}
		else if (i == flag)
		{
			if (close(pipex->fildes[i][READ]) == -1)
				error(0, NULL);
		}
		else
		{
			if (close(pipex->fildes[i][READ]) == -1)
				error(0, NULL);
			if (close(pipex->fildes[i][WRITE]) == -1)
				error(0, NULL);
		}
	}
}

void	init_pipe(t_pipex *pipex)
{
	int	i;

	i = -1;
	if (pipex->pipe_num == 0)
		return ;
	pipex->fildes = malloc((pipex->pipe_num) * sizeof(int *));
	if (pipex->fildes == NULL)
		error(0, NULL);
	while (++i < pipex->pipe_num)
	{
		pipex->fildes[i] = malloc(2 * sizeof(int));
		if (pipex->fildes[i] == NULL)
			error(0, NULL);
		if (pipe(pipex->fildes[i]) == -1)
			error(0, NULL);
	}
}

void	free_pipe(t_pipex *pipex)
{
	int	i;

	i = -1;
	if (pipex->pipe_num == 0)
		return ;
	while (++i < pipex->pipe_num)
		free(pipex->fildes[i]);
	free(pipex->fildes);
}
