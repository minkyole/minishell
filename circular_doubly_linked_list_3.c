/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   circular_doubly_linked_list_3.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/12 21:53:24 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:28 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	delete_curr_node(t_linked_list *linked_list, t_node *node)
{
	t_node	*tmp;

	tmp = node;
	node -> prev -> next = node -> next;
	node -> next -> prev = node -> prev;
	linked_list -> size--;
	free(tmp -> item);
	free(tmp);
}

void	delete_cmd_list(t_linked_list *linked_list, int flag)
{
	t_node	*node;

	node = linked_list -> head -> next;
	while (node != linked_list -> head)
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	free(linked_list -> head);
	if (flag == 1 && linked_list->here_doc_num != 0)
		free(linked_list -> here_doc_fd);
	free(linked_list);
}

void	add_after_curr_node(t_linked_list *linked_list, t_node *curr_node, \
char *new_item)
{
	t_node	*new_node;

	new_node = make_new_node(new_item);
	new_node -> next = curr_node -> next;
	new_node -> prev = curr_node;
	curr_node -> next -> prev = new_node;
	curr_node -> next = new_node;
	linked_list -> size++;
}

t_node	*copy_node(t_node *node)
{
	t_node	*ret;

	ret = make_new_node(0);
	ret -> item = ft_strdup(node -> item);
	ret -> key = ft_strdup(node -> key);
	return (ret);
}

void	swap_nodes(t_node *node1, t_node *node2)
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
