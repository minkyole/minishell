/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_branding.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 18:49:47 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/13 21:25:20 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	brand_type_with_double_quote(char **inp, \
t_linked_list *env_list, t_linked_list *cmd_list)
{
	*inp = ft_strtrim(*inp, "\"");
	if (cmd_list -> head -> prev -> type != HERE_DOC)
	{
		if (!ft_strncmp(*inp, "$?", 3))
		{
			free(*inp);
			*inp = ft_itoa(g_exit_status);
		}
		dollar_expend_in_double_quote(inp, env_list, cmd_list);
	}
	return (0);
}

int	brand_type_with_exit_status(char **inp)
{
	free(*inp);
	*inp = ft_itoa(g_exit_status);
	return (0);
}

int	is_builtin_command_signal(char **inp)
{
	if (!ft_strncmp(*inp, "echo", 5) || !ft_strncmp(*inp, "cd", 3) || \
	!ft_strncmp(*inp, "pwd", 4) || !ft_strncmp(*inp, "export", 7) || \
	!ft_strncmp(*inp, "unset", 6) || !ft_strncmp(*inp, "env", 4) \
	|| !ft_strncmp(*inp, "exit", 5))
		return (1);
	return (0);
}

int	is_redirection_file(t_linked_list *cmd_list)
{
	if (cmd_list -> head -> prev -> type == REDIRECTING_INPUT || \
	cmd_list -> head -> prev -> type == REDIRECTING_OUTPUT || \
	cmd_list -> head -> prev -> type == REDIRECTING_APPEND_OUTPUT || \
	cmd_list -> head -> prev -> type == HERE_DOC)
		return (1);
	return (0);
}

int	command_check(t_linked_list *cmd_list, int is_args, char **inp)
{
	if (is_redirection_file(cmd_list))
		return (REDIRECTING_FILE);
	if (is_args)
		return (ARGS);
	else if (is_builtin_command_signal(inp))
		return (BUILTIN);
	else if (*inp[0] == '\0')
		return (ZERO);
}

int	brand_type(char **inp, int is_args, \
t_linked_list *env_list, t_linked_list *cmd_list)
{
	if (*inp[0] == '\'')
		*inp = ft_strtrim(*inp, "\'");
	else if (*inp[0] == '\"')
		brand_type_with_double_quote(inp, env_list, cmd_list);
	else if (!ft_strncmp(*inp, "|", 1))
		return (PIPE);
	else if (!ft_strncmp(*inp, "<<", 2))
		return (HERE_DOC);
	else if (!ft_strncmp(*inp, ">>", 2))
		return (REDIRECTING_APPEND_OUTPUT);
	else if (!ft_strncmp(*inp, "<", 1))
		return (REDIRECTING_INPUT);
	else if (!ft_strncmp(*inp, ">", 1))
		return (REDIRECTING_OUTPUT);
	else if (!ft_strncmp(*inp, "$?", 3))
		brand_type_with_exit_status(inp);
	else if (cmd_list -> head -> prev -> type != HERE_DOC \
	&& dollar_expend_in_double_quote(inp, env_list))
		return (DOLLAR);
	command_check(cmd_list, is_args, inp);
	return (COMMAND);
}
