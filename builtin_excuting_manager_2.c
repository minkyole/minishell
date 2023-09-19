/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_excuting_manager_2.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 20:26:46 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:18 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	bulitin_find_redirection(t_linked_list *cmd_list)
{
	t_node	*node;

	node = cmd_list -> head -> next;
	while (node != cmd_list -> head)
	{
		if (node -> type == REDIRECTING_INPUT || node -> type == \
		REDIRECTING_APPEND_OUTPUT || node -> type == REDIRECTING_OUTPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", STDERR);
			if (node -> type == REDIRECTING_INPUT)
				bulitin_set_redirection(1, node->next->item);
			else if (node -> type == REDIRECTING_APPEND_OUTPUT)
				bulitin_set_redirection(3, node->next->item);
			else if (node -> type == REDIRECTING_OUTPUT)
				bulitin_set_redirection(2, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		node = node -> next;
	}
}

void	excute_builtin(t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list, int flag)
{
	if (flag == 1)
		ft_echo(cmd_list);
	else if (flag == 2)
		ft_pwd(cmd_list);
	else if (flag == 3)
		ft_exit(cmd_list);
	else if (flag == 4)
		ft_export(cmd_list, env_list, export_list, cmd_list -> head -> next);
	else if (flag == 5)
		ft_env(cmd_list, env_list);
	else if (flag == 6)
		ft_unset(cmd_list, env_list, export_list);
	else if (flag == 7)
		ft_cd(cmd_list, env_list);
}

void	start_builtin(t_linked_list *cmd_list, t_linked_list *env_list, \
t_linked_list *export_list, int flag)
{
	int	save_input;
	int	save_output;

	save_input = dup(STDIN);
	save_output = dup(STDOUT);
	bulitin_find_redirection(cmd_list);
	excute_builtin(cmd_list, env_list, export_list, flag);
	dup2(save_input, STDIN);
	dup2(save_output, STDOUT);
	close (save_input);
	close (save_output);
}

void	hide_ctrl_char(void)
{
	struct termios	term;

	tcgetattr(0, &term);
	term.c_lflag &= ~ECHOCTL;
	tcsetattr(0, TCSANOW, &term);
}
