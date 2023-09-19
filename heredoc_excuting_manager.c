/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_excuting_manager.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 20:29:26 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:46 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	receive_heredoc_input(t_node *limiter_node, int cnt, \
t_linked_list *cmd_list)
{
	char	*tmp;

	while (1)
	{
		ft_printf ("> ");
		tmp = get_next_line(STDIN);
		if (tmp == NULL)
			break ;
		if (ft_strncmp(limiter_node -> item, tmp, \
		(unsigned int)ft_strlen(limiter_node -> item)) == 0 && \
		tmp[ft_strlen(limiter_node -> item)] == '\n')
		{
			free(tmp);
			break ;
		}
		ft_putstr_fd(tmp, cmd_list -> here_doc_fd[cnt]);
		free(tmp);
	}
}

void	here_doc_input(t_linked_list *cmd_list, int cnt, t_node *limiter_node)
{
	int		i;
	char	*id;

	i = 0;
	while (1)
	{
		id = ft_itoa(i);
		cmd_list -> here_doc_name[cnt] = \
		ft_strjoin ("/tmp/minishell_heredoc", id);
		free(id);
		if (access(cmd_list -> here_doc_name[cnt], F_OK) != 0)
			break ;
		free(cmd_list -> here_doc_name[cnt]);
		i++;
	}
	cmd_list -> here_doc_fd[cnt] = open(cmd_list -> here_doc_name[cnt], \
	O_WRONLY | O_CREAT | O_TRUNC, 0644);
	receive_heredoc_input(limiter_node, cnt, cmd_list);
	close (cmd_list -> here_doc_fd[cnt]);
	free (limiter_node -> item);
	limiter_node -> item = ft_strdup(cmd_list -> here_doc_name[cnt]);
}

void	unlink_here_doc(t_linked_list *cmd_list, int num)
{
	int	i;

	i = 0;
	if (cmd_list -> here_doc_num == 0)
		return ;
	while (i < num)
	{
		if (unlink(cmd_list -> here_doc_name[i]) == -1)
			error(0, NULL);
		free(cmd_list -> here_doc_name[i]);
		++i;
	}
	free(cmd_list->here_doc_name);
}

void	here_doc_check(t_linked_list *cmd_list)
{
	t_node	*node;
	int		cnt;

	if (cmd_list -> here_doc_num == 0)
		return ;
	cmd_list -> here_doc_name = malloc (sizeof(char *) * \
	(cmd_list -> here_doc_num));
	cmd_list -> here_doc_fd = malloc (sizeof (int) * cmd_list -> here_doc_num);
	node = cmd_list -> head -> next;
	cnt = 0;
	while (node != cmd_list -> head)
	{
		if (node -> type == HERE_DOC)
		{
			here_doc_input(cmd_list, cnt, node -> next);
			free(node -> item);
			node -> item = ft_strdup("<");
			node -> type = REDIRECTING_INPUT;
			++cnt;
			node = node -> next;
		}
		node = node -> next;
	}
}
