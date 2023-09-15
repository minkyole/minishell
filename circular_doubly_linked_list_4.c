/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   circular_doubly_linked_list_4.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/14 17:37:19 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/14 17:37:21 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
