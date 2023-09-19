/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:24 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 19:04:43 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	handle_sigint(int signum)
{
	signum = 2;
	rl_on_new_line();
	printf("\n");
	rl_replace_line("", 0);
	rl_redisplay();
	return ;
}

void	handle_sigint_while_cat(int signum)
{
	signum = 2;
	rl_on_new_line();
	printf("\n");
	rl_replace_line("", 0);
	return ;
}

void	handle_sigquit(int signum)
{
	if (signum == SIGQUIT)
		return ;
}

void	check_signal(void)
{
	hide_ctrl_char();
	if (signal(SIGINT, handle_sigint) == SIG_ERR)
		exit(130);
	if (signal(SIGQUIT, handle_sigquit) == SIG_ERR)
		exit(130);
}

int	main(int argc, char **argv, char **env)
{
	t_linked_list	*cmd_list;
	t_linked_list	*env_list;
	t_linked_list	*export_list;
	char			*cmd;

	env_list = make_new_list();
	export_list = make_new_list();
	check_validate(argc);
	set_export_and_env_list(export_list, env_list, env);
	while (1)
	{	
		check_signal();
		cmd = readline("mongshell-1.0$ ");
		if (!cmd)
			exit(0);
		add_history(cmd);
		cmd_list = parse_input(cmd, env_list);
		print_all(cmd_list);
		if (!cmd_list || !is_valid_redirection_num(cmd_list) || \
		cmd_list -> command_num == 0)
			continue ;
		excute_command(argv, cmd_list, env_list, export_list);
	}
	exit (0);
}
