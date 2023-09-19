/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:14:33 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 20:38:08 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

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

t_node	*make_new_env_node(char *env, t_linked_list *export_list, \
t_linked_list *env_list)
{
	int		i;
	char	*key;
	char	*value;
	char	*environ_res;
	t_node	*node;

	i = 0;
	key = malloc(sizeof(char) * count_start_to_equals(env) + 1);
	value = malloc (sizeof(char) * calc_equal_to_end(env));
	while (*env && *env != '=')
		key[i++] = *env++;
	env++;
	key[i] = 0;
	i = 0;
	while (*env)
		value[i++] = *env++;
		env++;
	value[i] = 0;
	environ_res = find_environ(export_list, key, 1);
	delete_export_env(export_list, env_list, key);
	node = make_new_node(value);
	node -> key = key;
	if (!environ_res)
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
	g_exit_status = 0;
	delete_first(linked_list);
	if (check_if_export_args_is_one(linked_list, export_list))
		return (g_exit_status);
	node = linked_list -> head -> next;
	while (!(node == linked_list -> head || node -> type == PIPE))
	{
		if (!ft_strchr(get_first(linked_list), '='))
		{
			if (!is_only_include_alpha(node -> item, 1) || \
			find_environ(export_list, node -> item, 1))
			{
				delete_first(linked_list);
				node = linked_list -> head -> next;
				continue ;
			}
			add_last(export_list, make_env_node_2(ft_strdup(node -> item), 0));
		}
		else
			add_env_node_to_list(get_first(linked_list), export_list, env_list);
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	return (g_exit_status);
}

int	add_env_node_to_list(char *env, \
t_linked_list *export_list, t_linked_list *env_list)
{
	t_node	*node;

	if (*env == '=')
	{
		ft_putstr_fd("mongshell: export: \'", STDERR);
		ft_putstr_fd(env, STDERR);
		ft_putstr_fd("\': not a valid identifier\n", STDERR);
		g_exit_status = 1;
		return (0);
	}
	node = make_new_env_node(env, export_list, env_list);
	if (!is_only_include_alpha(node -> key, 1))
	{
		free(node -> key);
		if (node -> item)
			free(node -> item);
		free(node);
		return (0);
	}
	add_last(export_list, node);
	add_last(env_list, copy_node(node));
	return (1);
}
