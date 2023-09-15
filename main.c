/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:24 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/13 22:38:51 by minjeon2         ###   ########.fr       */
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
		exit(0) ;
}

void	check_signal(void)
{
	hide_ctrl_char();
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, handle_sigquit);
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

void	leaks()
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
	check_argc(argc);
	check_signal();
	parse_envp(env, env_list);
	parse_envp(env, export_list);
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
