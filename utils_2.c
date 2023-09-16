/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 20:39:06 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/14 21:28:11 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	mongshell_image_print(void)
{
	printf("\x1b[0;33m⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣖\n\
⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⡿⠁⠀⠙⣿⠙⣿⠋⣍⠻⡉⢉⣏⠉⣹⠉⠉⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣷⣀⠀⣠⣿⣤⣭⣤⣋⣴⣧⣼⣿⣤⣿⣤⣭⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⠉⠉⠉⠉⠙⠛⠛⠛⠛⠛⠛⢻⣿⣿⣿⣿⣷⠈⠉⢻⣿⣿⣷⠉⠉⢩⠉⠉⢻⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⠀⠀⢸⣿⣿⣿⣿⣿⣿⡇⠀⠀⣿⣿⣿⠿⠃⢀⣄⠈⠻⠿⢿⠀⠀⢸⠀⠀⢸⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⣧⣀⣀⣉⣉⠉⠉⣉⣉⣁⣀⣀⣿⣟⠒⠒⠚⠛⠛⠛⠒⠒⢻⠀⠀⢸⠀⠀⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣏⠉⠉⠉⠙⠛⠋⠀⠀⠙⠛⠛⠛⠋⠉⢻⣿⣿⣿⠀⠀⣎⣉⣉⣉⠀⠀⢸⠀⠀⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⣿⡿⠛⠋⠉⣉⣉⠉⠙⠛⢿⣿⣿⣿⣿⣿⡟⠒⠒⠛⠛⠛⠛⠂⠐⠛⠳⠶⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⡏⠀⠀⢰⣿⣿⣿⣿⡄⠀⠀⢹⣿⣿⣿⣿⣏⠉⠉⠉⠉⠉⠉⠙⠛⣛⣀⣀⣸⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⣧⡀⠀⠘⠿⣿⡿⠟⠁⠀⢀⣼⣿⣿⣿⣿⣿⡀⠀⠘⠿⠿⣿⣿⠿⠿⠿⠛⣫⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⣿⣿⣷⣶⣤⣤⣤⣤⣶⣾⣿⣿⣿⣿⣿⣿⣿⣷⣦⣄⣀⣀⣀⣀⣤⣤⣶⣾⣿⣿⣿⣿⣿⠀\n\
⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀\n\
⣿⣿⡿⠿⠿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠿⠿⠿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠿⠛⠀\n\
⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⠉⠙⠛⠛⠛⠛⠛⠛⠉⠉⠉⠀⠀⠀⠀⠀\n\x1b[0m\n");
	printf("\x1b[0;34m%21cminjeon2 minkyole\n\x1b[0m", ' ');
}

int	brand_type_append_after(char *inp, int is_args, t_linked_list *cmd_list)
{
	if (is_args)
		return (ARGS);
	else if (!ft_strncmp(inp, "$?", 3))
		return (CHECK_EXIT_STATUS);
	else if (!ft_strncmp(inp, "echo", 5) || !ft_strncmp(inp, "cd", 3) || \
	!ft_strncmp(inp, "pwd", 4) || !ft_strncmp(inp, "export", 7) || \
	!ft_strncmp(inp, "unset", 6) || !ft_strncmp(inp, "env", 4) \
	|| !ft_strncmp(inp, "exit", 5))
		return (BUILTIN);
	return (command_check(cmd_list, is_args, &inp));
}

int	check_validate(int argc)
{
	if (argc != 1)
		error(0, NULL);
	mongshell_image_print();
	return (1);
}

t_linked_list	*parse_input(char *cmd, t_linked_list *env_list)
{
	int				*token_combine;
	char			**token;
	t_linked_list	*ret;

	token = cut_character_array(cmd, &token_combine);
	if (token == NULL)
		return (NULL);
	ret = parse_cmd(token, env_list, token_combine);
	free(token);
	free(token_combine);
	return (ret);
}

int	is_valid_redirection_num(t_linked_list *cmd_list)
{
	if (cmd_list -> redirection_num != cmd_list -> redirection_file_num || \
	cmd_list->command_num != cmd_list->pipe_num + 1)
	{
		ft_putstr_fd("syntax error\n", 2);
		g_exit_status = 127;
		delete_cmd_list(cmd_list, 0);
		return (0);
	}
	return (1);
}
