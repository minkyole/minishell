/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:24 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/14 21:51:10 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_sigint(int signum)
{
	signum = 2;
	rl_on_new_line();
	rl_replace_line("\n", 0);
	rl_redisplay();
	return ;
}

void	handle_sigquit(int signum)
{
	if (signum == SIGQUIT)
		exit(0);
}

void	check_signal(void)
{
	hide_ctrl_char();
	if (signal(SIGINT, handle_sigint) == SIG_ERR)
		exit(130);
	if (signal(SIGQUIT, handle_sigquit) == SIG_ERR)
		exit(130);
}

void	leaks(void)
{
	system("leaks minishell");
}

int	main(int argc, char **argv, char **env)
{
	t_linked_list	*cmd_list;
	t_linked_list	*env_list;
	t_linked_list	*export_list;
	char			*cmd;

	atexit(leaks);
	env_list = make_new_list();
	export_list = make_new_list();
	check_signal();
	check_validate(argc);
	set_export_and_env_list(export_list, env_list, env);
	while (1)
	{
		cmd = readline("mongshell-1.0$ ");
		if (!cmd)
			exit(0);
		add_history(cmd);
		cmd_list = parse_input(cmd, env_list);
		print_all(cmd_list);
		if (!cmd_list || cmd_list -> command_num == 0 || \
		!is_valid_redirection_num(cmd_list))
			continue ;
		if ((!excute_command(argv, cmd_list, env_list, export_list)))
			continue ;
	}
	exit (0);
}
