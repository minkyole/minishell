/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   circular_doubly_linked_list_4.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/14 17:37:19 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:31 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

int	delete_first_not_free_item(t_linked_list *list)
{
	t_node	*head;
	t_node	*node_saver;

	if (!list)
		return (0);
	head = list -> head;
	node_saver = head -> next;
	head -> next -> next -> prev = head;
	head -> next = head -> next -> next;
	free(node_saver);
	list -> size -= 1;
	return (1);
}
