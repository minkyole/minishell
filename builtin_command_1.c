/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:14:33 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/14 20:37:59 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_start_to_equals(char *env)
{
	int	i;

	i = 0;
	while (i < (int) ft_strlen(env))
	{
		if (env[i] == '=')
			return (i);
		i++;
	}
	return (0);
}

t_node	*make_new_env_node(char *env, t_linked_list *export_list)
{
	int		i;
	char	*key;
	char	*value;
	char	*environ_res;
	t_node	*node;

	i = 0;
	key = malloc(sizeof(char) * count_start_to_equals(env));
	value = malloc (sizeof(char) * \
	(int) ft_strlen(env) - count_start_to_equals(env) + 1);
	while (*env && *env != '=')
		key[i++] = *env++;
	env++;
	i = 0;
	while (*env)
		value[i++] = *env++;
		env++;
	environ_res = find_environ(export_list, key, 1);
	if (environ_res)
		delete_environ(export_list, key);
	node = make_new_node(value);
	node -> key = key;
	free(environ_res);
	return (node);
}

int	check_if_export_args_is_one(t_linked_list *cmd_list, \
t_linked_list *export_list)
{
	t_node	*node;

	node = cmd_list -> head -> next;
	if (node == cmd_list -> head)
	{
		print_export(export_list);
		return (1);
	}
	return (0);
}

int	ft_export(t_linked_list *linked_list, t_linked_list *env_list, \
t_linked_list *export_list, t_node *node)
{
	t_node	*tmp;
	char	*env;

	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "export", 7))
		delete_first(linked_list);
	if (check_if_export_args_is_one(linked_list, export_list))
		return (g_exit_status);
	env = get_first(linked_list);
	if (!ft_strchr(env, '='))
	{
		node = linked_list -> head -> next;
		while (!(node == linked_list -> head || node -> type == PIPE))
		{
			if (!is_only_include_alpha(ft_strdup(node -> item)) || \
			find_environ(export_list, node -> item, 1)[0] != '\0')
				break ;
			tmp = make_new_node(0);
			tmp -> key = node -> item;
			add_last(export_list, tmp);
			node = node -> next;
		}
		return (g_exit_status);
	}
	add_env_node_to_list(env, export_list, env_list);
	return (g_exit_status);
}

int	add_env_node_to_list(char *env, \
t_linked_list *export_list, t_linked_list *env_list)
{
	t_node	*node;

	node = make_new_env_node(env, export_list);
	if (!is_only_include_alpha(ft_strdup(node -> key)))
	{
		free(node -> key);
		free(node -> item);
		free(node);
		return (0);
	}
	add_last(export_list, node);
	add_last(env_list, copy_node(node));
	return (1);
}
