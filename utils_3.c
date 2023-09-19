/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/14 15:56:58 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 19:03:22 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	set_export_and_env_list(t_linked_list *export_list, \
t_linked_list *env_list, char **env)
{
	if (env)
	{	
		parse_envp(env, env_list);
		parse_envp(env, export_list);
	}
}

void	delete_nodes(t_linked_list *cmd_list)
{
	t_node	*node;

	node = cmd_list -> head -> next;
	while (!(node == cmd_list -> head || node -> type == PIPE))
	{
		delete_first(cmd_list);
		node = cmd_list -> head -> next;
	}
}

void	check_middle(char *inp, int i, int is_export)
{
	if (is_export)
	{
		if (inp[i] != '=')
		{
			ft_putstr_fd("mongshell: export: \'", STDERR);
			ft_putstr_fd(inp, STDERR);
			ft_putstr_fd("\': not a valid identifier\n", STDERR);
			g_exit_status = 1;
		}
	}
	else
	{
		ft_putstr_fd("mongshell: unset: \'", STDERR);
		ft_putstr_fd(inp, STDERR);
		ft_putstr_fd("\': not a valid identifier\n", STDERR);
		g_exit_status = 1;
	}
}

void	excute_command(char **argv, t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list)
{
	int	builtin;

	if (signal(SIGINT, handle_sigint_while_cat) == SIG_ERR)
		exit(130);
	builtin = check_builtin(cmd_list);
	arrange_export_list(export_list);
	here_doc_check(cmd_list);
	if (builtin && cmd_list->command_num == 1)
		start_builtin(cmd_list, env_list, export_list, builtin);
	else
		cmd_start (argv, cmd_list, env_list, export_list);
	unlink_here_doc(cmd_list, cmd_list -> here_doc_num);
	delete_cmd_list(cmd_list, 1);
}

void	free_two_dimension_array_str(char **str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return ;
	while (str[i])
	{
		free(str[i]);
		++i;
	}
	free(str);
}
