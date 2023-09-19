/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environ_manager_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 22:04:52 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:34 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

t_node	*make_new_envp_node(char *key, char *item)
{
	t_node	*node;

	node = malloc (sizeof(t_node));
	if (!node)
		return (0);
	node -> item = item;
	node -> key = key;
	node -> prev = node;
	node -> next = node;
	return (node);
}

void	parse_envp(char **env, t_linked_list *env_list)
{
	int		i;
	int		j;
	int		k;
	char	*key;
	char	*value;

	i = 0;
	while (env[i])
	{
		j = 0;
		key = malloc(sizeof(char) * count_start_to_equals(env[i]) + 1);
		value = malloc (sizeof(char) * (int) ft_strlen(env[i]) \
		- count_start_to_equals(env[i]) + 1);
		while (env[i][j] && env[i][j] != '=')
		{
			key[j] = env[i][j];
			j++;
		}
		key[j] = 0;
		j++;
		k = 0;
		while (env[i][j])
			value[k++] = env[i][j++];
		value[k] = 0;
		add_last(env_list, make_new_envp_node(key, value));
		i++;
	}
}

void	expand_dollar_to_environ(t_linked_list *cmd_list, \
t_linked_list *env_list)
{
	t_node	*node;
	char	*tmp;

	node = cmd_list -> head -> next;
	while (node != cmd_list -> head)
	{
		if (node -> type == DOLLAR)
		{
			tmp = node -> item;
			node -> item++;
			node -> item = find_environ(env_list, node -> item, 0);
			free(node -> item);
			break ;
		}
		node = node -> next;
	}
}
