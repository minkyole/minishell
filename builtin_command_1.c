/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_command_1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:14:33 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/02 19:19:03 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int check_if_option_activated(t_linked_list *linked_list)
{
	t_node *node;

	node = linked_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "echo", 5))
	{
		delete_first(linked_list);
		node = linked_list -> head -> next;
		if (node -> type == ARGS && !ft_strncmp(node -> item, "-n", 3))
		{
			delete_first(linked_list);
			return (1);
		}
	}
	return (0);
}

int	ft_echo(t_linked_list *linked_list)
{
	int		is_option_activated;
	int		exit_status;
	t_node	*node;

	exit_status = 0;
	is_option_activated = check_if_option_activated(linked_list);
	node = linked_list -> head -> next;
	while (node != linked_list -> head && node -> type != PIPE)
	{
		if (node -> next == linked_list -> head)
			printf("%s", node -> item);
		else
			printf("%s ", node -> item);
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	if (!is_option_activated)
		printf("\n");
	return (exit_status);
}

int	ft_pwd(t_linked_list *linked_list)
{
	t_node	*node;
	char	cwd[1024];
	int		exit_status;

	node = linked_list -> head -> next;
	exit_status = 0;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "pwd", 4))
	{
		node = node -> next;
		delete_first(linked_list);
	}
	while (!(node == linked_list -> head || node -> type == PIPE))
	{
		if (node -> item && node -> item[0] == '-')
			exit_status = 1;
		delete_first(linked_list);
		node = linked_list -> head -> next;
	}
	printf("%s\n", getcwd(cwd, sizeof (cwd)));
	return (exit_status);
}

int	ft_exit(t_linked_list *linked_list)
{
	t_node	*node;
	int		i;

	i = 0;
	node = linked_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "exit", 5))
	{
		node = node -> next;
		delete_first(linked_list);
	}
	node = linked_list -> head -> next;
	if (node -> type == ARGS)
	{
		while (node -> item[i])
		{
			if (!ft_isdigit(node -> item[i]))
			{
				printf("numeric argument required !");
				exit (1);
			}
			i++;
		}
		exit((int) node -> item[i]);
	}
	exit (0);
}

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

void	add_to_export_list(t_linked_list *linked_list, \
t_linked_list *export_list)
{
	t_node	*node;
	t_node	*tmp;

	node = linked_list -> head -> next;
	while (!(node == linked_list -> head || node -> type == PIPE))
	{
		tmp = make_new_node(0);
		tmp -> key = node -> item;
		add_last(export_list, tmp);
		node = node -> next;
	}
}

void	add_to_env_list(t_linked_list *env_list, char * env)
{
	char	*key;
	char	*value;
	t_node	*node;
	int		i;

	i = 0;
	key = malloc(sizeof(char) * count_start_to_equals(env));
	value = malloc (sizeof(char) * (int) ft_strlen(env) - \
	count_start_to_equals(env) + 1);
	while (*env && *env != '=')
		key[i++] = (*env)++;
	env++;
	i = 0;
	while (*env)
		value[i++] = (*env)++;
	if (find_environ(env_list, key))
		delete_environ(env_list, key);
	node = make_new_node(value);
	node -> key = key;
	add_last(env_list, node);
}

int ft_export(t_linked_list *linked_list, t_linked_list *env_list, \
t_linked_list *export_list)
{
	t_node	*node;
	char	*env;
	int		i;
	int		exit_status;

	i = 0;
	exit_status = 0;
	node = linked_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "export", 7))
		delete_first(linked_list);
	node = linked_list -> head -> next;
	if (node == linked_list -> head)
	{
		print_export(export_list);
		return (exit_status);	
	}
	env = get_first(linked_list);
	if (!ft_strchr(env, '='))
	{
		add_to_export_list(linked_list, export_list);
		return (exit_status);
	}
	add_to_env_list(env_list, env);
	return (exit_status);
}

int	ft_env(t_linked_list *cmd_list, t_linked_list *env_list)
{
	int		exit_status;
	t_node	*node;

	node = cmd_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "env", 4))
		delete_first(cmd_list);
	node = cmd_list -> head -> next;
	while (!(node == cmd_list -> head || node -> type == PIPE))
	{
		printf("env: %s: No such file or directory", node -> item);
		exit (1);
	}
	exit_status = 0;
	print_environ(env_list);
	return (exit_status);
}

int ft_unset(t_linked_list *cmd_list, t_linked_list *env_list)
{
	int		exit_status;
	char	*target;
	t_node	*node;

	exit_status = 0;
	node = cmd_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "unset", 6))
		delete_first(cmd_list);
	node = cmd_list -> head -> next;
	if (node == cmd_list -> head || node -> type == PIPE)
		return (1);
	target = find_environ(env_list, node -> item);
	if (!target)
		return (1);
	delete_environ(env_list, node -> item);
	return (exit_status);
}

int	ft_cd(t_linked_list *cmd_list, t_linked_list *env_list)
{
	int				exit_status;
	t_node			*node;
	int				is_open_failed;

	exit_status = 0;
	is_open_failed = 0;
	node = cmd_list -> head -> next;
	if (node -> type == BUILTIN && !ft_strncmp(node -> item, "cd", 3))
		delete_first(cmd_list);
	node = cmd_list -> head -> next;
	if (node == cmd_list -> head)
		chdir(find_environ(env_list, "HOME"));
	else
		is_open_failed = chdir(node -> item);
	if (is_open_failed == -1)
		printf("mongshell: cd: %s: No such file or directory\n", node -> item);
	delete_first(cmd_list);
	node = cmd_list -> head -> next;
	while (!(node == cmd_list -> head || node -> type == PIPE))
	{
		delete_first(cmd_list);
		node = cmd_list -> head -> next;
	}
	return (exit_status);
}