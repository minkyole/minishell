/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_5.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/19 21:32:58 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 21:32:59 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	print_exit_error(t_node *node)
{
	ft_putstr_fd("mongshell: exit: ", STDERR);
	ft_putstr_fd(node -> item, STDERR);
	ft_putstr_fd(": numeric argument required\n", STDERR);
}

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
