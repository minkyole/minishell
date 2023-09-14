/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environ_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 15:37:17 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/14 18:35:22 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_environ(t_linked_list *linked_list, char *key, char *value)
{
	t_node	*node;

	node = make_new_node(value);
	node -> key = key;
	add_last(linked_list, node);
}

char	*find_environ(t_linked_list *linked_list, char *key, int return_key)
{
	t_node	*node;
	int		i;

	i = 0;
	node = linked_list -> head -> next;
	while (i < linked_list -> size)
	{
		if (!ft_strncmp(node -> key, key, \
		max(ft_strlen(node -> key), ft_strlen(key))))
		{
			if (return_key)
				return (node -> key);
			else
				return (node -> item);
		}
		i++;
		node = node -> next;
	}
	return (ft_strdup(""));
}

void	delete_environ(t_linked_list *linked_list, char *key)
{
	t_node	*node;

	node = linked_list -> head -> next;
	while (node != linked_list -> head)
	{
		if (!ft_strncmp(node -> key, key, max(ft_strlen(node -> key), \
		ft_strlen(key))))
		{
			node -> prev -> next = node -> next;
			node -> next -> prev = node -> prev;
			free(node);
			linked_list -> size --;
			return ;
		}
		node = node -> next;
	}
}

void	print_environ(t_linked_list *linked_list)
{
	t_node	*node;

	linked_list -> head -> item = "hello";
	printf("%s\n", linked_list -> head -> item);
	node = linked_list -> head -> next;
	while (node != linked_list -> head)
	{
		printf("%s=%s\n", node -> key, node ->item);
		node = node -> next;
	}
}

void	print_export(t_linked_list *linked_list)
{
	t_node	*node;

	node = linked_list -> head -> next;
	while (node != linked_list -> head)
	{
		if (!node -> item)
			printf("declare -x %s\n", node -> key);
		else
			printf("declare -x %s=\"%s\"\n", node -> key, node ->item);
		node = node -> next;
	}
}
