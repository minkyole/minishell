/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:14:33 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/12 21:32:35 by minjeon2         ###   ########.fr       */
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
	environ_res = find_environ(export_list, key);
	if (environ_res)
		delete_environ(export_list, key);
	node = make_new_node(value);
	node -> key = key;
	free(environ_res);
	return (node);
}

int	check_if_export_args_is_one(t_linked_list *cmd_list,\
 t_linked_list *export_list)
{
	t_node *node;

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
	t_node 	*tmp;
	char	*env;

	exit_status = 0;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "export", 7))
		delete_first(linked_list);
	if (check_if_export_args_is_one(linked_list, export_list))
		return (exit_status);
    env = get_first(linked_list);
	if (!ft_strchr(env, '='))
	{
        node = linked_list -> head -> next;
		while (!(node == linked_list -> head || node -> type == PIPE))
		{
			tmp = make_new_node(0);
			tmp -> key = node -> item;
			add_last(export_list, tmp);
            node = node -> next;
		}
		return (exit_status);
	}
    node = make_new_env_node(env, export_list);
	add_last(export_list, node);
	add_last(env_list, copy_node(node));
	return (exit_status);
}

void	delete_nodes(t_linked_list *cmd_list)
{
	t_node *node;

	node = cmd_list -> head -> next;
	while (!(node == cmd_list -> head || node -> type == PIPE))
	{
		delete_first(cmd_list);
		node = cmd_list -> head -> next;
	}
}