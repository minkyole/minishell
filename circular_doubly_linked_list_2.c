/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   circular_doubly_linked_list_2.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 01:11:34 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/02 19:10:59 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	delete_last(t_linked_list *list)
{	
	t_node	*head;
	t_node	*node_saver;

	if (!list)
		return (0);
	head = list -> head;
	node_saver = head -> prev;
	head -> prev -> prev -> next = head;
	head -> prev = head -> prev -> prev;
	free(node_saver);
	list -> size -= 1;
	return (1);
}

int	delete_first(t_linked_list *list)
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

char	*get_first(t_linked_list *list)
{
	t_node	*head;
	t_node	*node;

	head = list -> head;
	node = head -> next;
	return (node -> item);
}

char	*get_last(t_linked_list *list)
{
	t_node	*head;
	t_node	*node;

	head = list -> head;
	node = head -> prev;
	return (node -> item);
}

void	delete_all(t_linked_list *list)
{
	t_node	*node;

	node = list -> head -> next;
	while (node != list -> head)
	{
		delete_first(list);
		node = list -> head -> next;
	}
	free(list -> head);
	free(list);
}

void swap_nodes(t_node *node1, t_node *node2)
{
	char	*item_tmp;
	char	*key_tmp;
	int		type_tmp;

	item_tmp = node1 -> item;
	node1 -> item = node2 -> item;
	node2 -> item = item_tmp;
	key_tmp = node1 -> key;
	node1 -> key = node2 -> key;
	node2 -> key = key_tmp;
	type_tmp = node1 -> type;
	node1 -> type = node2 -> type;
	node2 -> type = type_tmp;
}
