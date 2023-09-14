/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_excuting_manager.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 20:29:26 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/14 21:09:55 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
	char	*tmp;

	i = 0;
	while (1)
	{
		id = ft_itoa(i);
		tmp = ft_strjoin("minishell_heredoc", id);
		cmd_list -> here_doc_name[cnt] = ft_strjoin ("/tmp/", tmp);
		free (tmp);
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
	limiter_node -> item = cmd_list -> here_doc_name[cnt];
}

void	unlink_here_doc(t_linked_list *cmd_list, int num)
{
	int	i;

	i = 0;
	while (i < num)
	{
		if (unlink(cmd_list -> here_doc_name[i]) == -1)
			error(0, NULL);
		++i;
	}
}

int	is_redirecting_file(int type, t_linked_list *cmd_list, int cnt)
{
	if (type != REDIRECTING_FILE)
	{
		ft_putstr_fd("mongshell : syntax error redirection\n", 2);
		unlink_here_doc (cmd_list, cnt);
		return (0);
	}
	return (1);
}

int	here_doc_check(t_linked_list *cmd_list)
{
	t_node	*node;
	int		cnt;

	cmd_list -> here_doc_name = malloc (sizeof(char *) * \
	cmd_list -> here_doc_num);
	cmd_list -> here_doc_fd = malloc (sizeof (int) * cmd_list -> here_doc_num);
	node = cmd_list -> head -> next;
	cnt = 0;
	while (node != cmd_list -> head)
	{
		if (node -> type == HERE_DOC)
		{
			if (!is_redirecting_file(node -> next -> type, cmd_list, cnt))
				return (1);
			here_doc_input(cmd_list, cnt, node -> next);
			free(node -> item);
			node -> item = ft_strdup("<");
			node -> type = REDIRECTING_INPUT;
			++cnt;
			node = node -> next;
		}
		node = node -> next;
	}
	return (0);
}
