/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:02:08 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:17:54 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	free_two_dimension_array(char **str, int n)
{
	int	i;

	i = -1;
	while (++i < n)
		free(str[i]);
	free(str);
}

int	max(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

t_node	*find_node_by_idx(t_linked_list *export_list, int idx)
{
	t_node	*node;

	node = export_list -> head -> next;
	while (idx)
	{
		node = node -> next;
		idx--;
	}
	return (node);
}

void	arrange_export_list(t_linked_list *export_list)
{
	int	size;
	int	i;
	int	j;

	i = 0;
	size = export_list -> size;
	while (i < size - 1)
	{
		j = i;
		while (j < size)
		{
			if (ft_strncmp(find_node_by_idx(export_list, i)-> key, \
			find_node_by_idx(export_list, j)-> key, \
			max(ft_strlen(find_node_by_idx(export_list, i)-> key), \
			ft_strlen(find_node_by_idx(export_list, j)-> key))) > 0)
				swap_nodes(find_node_by_idx(export_list, j), \
				find_node_by_idx(export_list, i));
			j++;
		}
		i++;
	}
}

char	**convert_linked_list_to_array(t_linked_list *linked_list)
{
	t_node	*node;
	char	**return_value;
	int		i;
	char	*join_res;

	node = linked_list -> head -> next;
	if (node == linked_list -> head)
		return (NULL);
	return_value = malloc (sizeof (char *) * linked_list -> size + 1);
	if (!return_value)
		error(0, NULL);
	i = 0;
	while (node != linked_list -> head)
	{
		join_res = ft_strjoin(node -> key, "=");
		return_value[i] = ft_strjoin(join_res, node -> item);
		free(join_res);
		i++;
		node = node -> next;
	}
	return_value[i] = NULL;
	return (return_value);
}
