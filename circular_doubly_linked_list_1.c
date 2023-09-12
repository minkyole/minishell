/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   circular_doubly_linked_list_1.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 01:10:51 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/12 19:43:29 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_linked_list	*make_new_list(void)
{
	t_linked_list	*list;
	t_node			*head;

	list = malloc (sizeof(t_linked_list));
	if (!list)
		return (0);
	head = make_new_node(0);
	head -> next = head;
	head -> prev = head;
	head ->type = HEAD;
	list -> head = head;
	list -> size = 0;
	list -> command_num = 0;
	list -> here_doc_num = 0;
	list -> redirection_num = 0;
	list -> redirection_file_num = 0;
	return (list);
}

t_node	*make_new_node(char *item)
{
	t_node	*node;

	node = malloc (sizeof(t_node));
	if (!node)
		return (0);
	node -> item = item;
	node -> prev = node;
	node -> next = node;
	return (node);
}

int	add_first(t_linked_list *list, t_node *new_node)
{
	t_node	*head;

	if (!list || !new_node)
		return (0);
	head = list->head;
	head->next->prev = new_node;
	new_node->next = head -> next;
	new_node->prev = head;
	head -> next = new_node;
	list -> size += 1;
	return (1);
}

int	add_last(t_linked_list *list, t_node *new_node)
{
	t_node	*head;

	if (!list | !new_node)
		return (0);
	head = list -> head;
	new_node -> next = head;
	head -> prev -> next = new_node;
	new_node -> prev = head -> prev;
	head -> prev = new_node;
	list -> size += 1;
	return (1);
}

int	print_all(t_linked_list *list)
{
	t_node	*node;
	int		size;
	int		i;

	if (!list)
		return (0);
	i = 0;
	size = list -> size;
	node = list -> head -> next;
	while (i < size)
	{
		printf("%s\n", node -> key);
		printf("%s\n", node -> item);
		node = node -> next;
		i++;
	}
	return (1);
}

void	delete_curr_node(t_linked_list *linked_list, t_node *node)
{
	t_node *tmp;

	tmp = node;
	node -> prev -> next = node -> next;
	node -> next -> prev = node -> prev;
	linked_list -> size--;
	free(tmp);
}

void	delete_cmd_list(t_linked_list *linked_list)
{
	t_node *node;

	node = linked_list -> head -> next;
	while (node != linked_list -> head)
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	free(linked_list -> here_doc_fd);
	free_two_dimension_array(linked_list -> here_doc_name, linked_list -> here_doc_num);
}

void	add_after_curr_node(t_linked_list *linked_list, t_node *curr_node, char *new_item)
{
	t_node *new_node;

	new_node = make_new_node(new_item);
	new_node -> next = curr_node -> next;
	new_node -> prev = curr_node;
	curr_node -> next -> prev = new_node;
	curr_node -> next = new_node;
	linked_list -> size++;
}

t_node *copy_node(t_node *node)
{
	t_node *ret;

	ret = make_new_node(node -> item);
	ret -> key = node -> key;
	return (ret);
}