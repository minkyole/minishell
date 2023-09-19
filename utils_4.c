/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/15 16:34:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 20:36:20 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	dollar_split_free(char **str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return ;
	while (str[i + 1])
	{
		free(str[i]);
		++i;
	}
	free(str);
}

t_node	*make_env_node_2(char *key, char *value)
{
	t_node	*node;

	node = make_new_node(value);
	node -> key = key;
	return (node);
}

void	delete_while_encounter_head(t_linked_list *linked_list, t_node *node)
{
	g_exit_status = 1;
	ft_putstr_fd("mongshell: exit: too many arguments\n", STDERR);
	while (node != linked_list -> head)
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
}

void	delete_export_env(t_linked_list *export_list, \
t_linked_list *env_list, char *key)
{
	delete_environ(export_list, key);
	delete_environ(env_list, key);
}

int	calc_equal_to_end(char *env)
{
	return (ft_strlen(env) - count_start_to_equals(env) + 1);
}
