/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/14 15:56:58 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/14 22:43:11 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_export_and_env_list(t_linked_list *export_list, \
t_linked_list *env_list, char **env)
{
	if (env)
	{	
		parse_envp(env, env_list);
		parse_envp(env, export_list);
	}
	export_list = make_new_list();
	env_list = make_new_list();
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

int	is_only_include_alpha(char *inp)
{
	int	i;

	i = 0;
	if (!ft_isalpha(*inp))
	{
		printf("mongshell: export: '%s': not a valid identifier\n", inp);
		g_exit_status = 1;
		return (0);
	}
	while (inp[i])
	{
		if (!(ft_isdigit(inp[i]) || ft_isalpha(inp[i])))
		{
			printf("mongshell: export: '%s': not a valid identifier\n", inp);
			g_exit_status = 1;
			return (0);
		}
		i++;
	}
	return (1);
}

int	excute_command(char **argv, t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list)
{
	int	builtin;

	builtin = check_builtin(cmd_list);
	arrange_export_list(export_list);
	if (here_doc_check(cmd_list) == 1)
		return (0);
	if (builtin && cmd_list->command_num == 1)
		start_builtin(cmd_list, env_list, export_list, builtin);
	else
		cmd_start (argv, cmd_list, env_list, export_list);
	unlink_here_doc(cmd_list, cmd_list -> here_doc_num);
	delete_cmd_list(cmd_list);
	return (1);
}

void	free_two_dimension_array_str(char **str)
{
    int i;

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

void	dollar_split_free(char **str)
{
    int i;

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
