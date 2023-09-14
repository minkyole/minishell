/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util2_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:47:00 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/14 21:09:26 by minjeon2         ###   ########.fr       */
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

void	free_pipe(t_pipex *pipex, pid_t **pid_arr)
{
	int	i;

	i = -1;
	if (pipex->pipe_num == 0)
		return ;
	while (++i < pipex->pipe_num)
		free(pipex->fildes[i]);
	free(pipex->fildes);
	free(*pid_arr);
}

void	pipex_array_reset(t_pipex *pipex, t_linked_list *cmd_list)
{
	int		i;
	t_node	*node;

	i = 0;
	while (pipex->cmd[i])
	{
		free(pipex->cmd[i]);
		i++;
	}
	free(pipex->cmd[i]);
	free(pipex->cmd);
	pipex->cmd = malloc((cmd_list->size + 1) * sizeof(char *));
	if (!pipex -> cmd)
		error(0, NULL);
	i = 0;
	node = cmd_list->head->next;
	while (i < cmd_list->size)
	{
		pipex->cmd[i] = ft_strdup(node->item);
		node = node->next;
		++i;
	}
	pipex->cmd[i] = NULL;
}

void	find_redirection(t_linked_list *cmd_list, t_pipex *pipex)
{
	t_node	*node;

	node = cmd_list -> head -> next;
	while (node != cmd_list -> head)
	{
		if (node -> type == REDIRECTING_INPUT || node -> type == \
		REDIRECTING_APPEND_OUTPUT || node -> type == REDIRECTING_OUTPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			if (node -> type == REDIRECTING_INPUT)
				set_redirection(pipex, 1, node->next->item);
			else if (node -> type == REDIRECTING_APPEND_OUTPUT)
				set_redirection(pipex, 3, node->next->item);
			else if (node -> type == REDIRECTING_OUTPUT)
				set_redirection(pipex, 2, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		node = node -> next;
	}
	pipex_array_reset(pipex, cmd_list);
}
