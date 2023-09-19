/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_branding2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 22:06:53 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:17:41 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

int	is_redirection_file(t_linked_list *cmd_list)
{
	if (cmd_list -> head -> prev -> type == REDIRECTING_INPUT || \
	cmd_list -> head -> prev -> type == REDIRECTING_OUTPUT || \
	cmd_list -> head -> prev -> type == REDIRECTING_APPEND_OUTPUT || \
	cmd_list -> head -> prev -> type == HERE_DOC)
		return (1);
	return (0);
}

void	brand_type_with_exit_status(char **inp, t_linked_list *cmd_list)
{
	if (cmd_list->head->prev->type == HERE_DOC)
		return ;
	free(*inp);
	*inp = ft_itoa(g_exit_status);
	return ;
}
