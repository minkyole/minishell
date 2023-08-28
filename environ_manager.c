/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environ_manager.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 15:37:17 by minjeon2          #+#    #+#             */
/*   Updated: 2023/08/28 15:56:31 by minjeon2         ###   ########.fr       */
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

char	*find_environ(t_linked_list *linked_list, char *key)
{
	t_node *node;

	node = linked_list -> head -> next;
	while (node != linked_list -> head)
	{
		if (ft_strncmp(node -> key, key,))
		{}
		node = node -> next;
	}

}
