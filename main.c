/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:24 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/11 17:19:52 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	mongshell_image_print(void)
{
	// ANSI Escape 코드를 사용하여 빨간색 텍스트 출력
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

int dollar_expend_in_double_quote(char **inp, t_linked_list *env_list)
{
	int start;
	int	i;
	int	dollar_size;
	char *prev_str;
	char *dollar_str;
	char *temp;
	int	dollar_flag = 0;

	i = 0;
	while (1)
	{
		if ((*inp)[i] == '$')
		{
			start = i;
			dollar_flag = 1;
			while ((*inp)[++i] != '\0' && (*inp)[i] != '$' && (*inp)[i] != ' ')
				;
			if (start + 1 == i)
				continue ;
			prev_str = malloc (start + 1);
			ft_memcpy(prev_str, *inp, start);
			dollar_str = malloc (i - start);
			ft_memcpy(dollar_str, &(*inp)[start + 1], i - start - 1);
			temp = ft_strdup(find_environ(env_list, dollar_str));
			dollar_size = ft_strlen(temp);
			free(dollar_str);
			dollar_str = temp;
			temp = ft_strjoin(prev_str, dollar_str);
			free (dollar_str);
			free(prev_str);
			dollar_str = temp;
			temp = ft_strjoin(dollar_str, &(*inp)[i]),ft_strlen(&(*inp)[i]);
			free (dollar_str);
			free (*inp);
			*inp = temp;
			i = i - (i - start - dollar_size) - 1;
		}
		if ((*inp)[i] == '\0')
			break ;
		i++;
	}
	return (dollar_flag);
}

int brand_type_append_after(char *inp, int is_args)
{
	if(is_args)
		return (ARGS);
	else if (!ft_strncmp(inp, "$?", 3))
		return (CHECK_EXIT_STATUS); // ㅁㅝ가맞지 확확인인필필요
	else if (!ft_strncmp(inp, "echo", 5) || !ft_strncmp(inp, "cd", 3) || !ft_strncmp(inp, "pwd", 4) \
	|| !ft_strncmp(inp, "export", 7) || !ft_strncmp(inp, "unset", 6) || !ft_strncmp(inp, "env", 4) \
	|| !ft_strncmp(inp, "exit", 5))
		return (BUILTIN);
	return (COMMAND);
}

int brand_type(char **inp, int is_args, t_linked_list *env_list, t_linked_list *cmd_list)
{
	if (*inp[0] == '\'')
		*inp = ft_strtrim(*inp, "\'");
	else if (*inp[0] == '\"')
	{
		*inp = ft_strtrim(*inp, "\"");
		if (cmd_list -> head -> prev -> type != HERE_DOC)
		{
			if (!ft_strncmp(*inp, "$?", 3))
			{
				free(*inp);
				*inp = ft_itoa(exit_status);
			}
			dollar_expend_in_double_quote(inp, env_list);
		}
	}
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
	{
		free(*inp);
		*inp = ft_itoa(exit_status);
	}
	else if (cmd_list -> head -> prev -> type != HERE_DOC)
	{
		if (dollar_expend_in_double_quote(inp, env_list))
			return (DOLLAR);
	}
	if (cmd_list -> head -> prev -> type == REDIRECTING_INPUT || cmd_list -> head -> prev -> type == REDIRECTING_OUTPUT || \
	cmd_list -> head -> prev -> type == REDIRECTING_APPEND_OUTPUT || cmd_list -> head -> prev -> type == HERE_DOC)
		return (REDIRECTING_FILE);
	if(is_args)
		return (ARGS);
	else if (!ft_strncmp(*inp, "echo", 5) || !ft_strncmp(*inp, "cd", 3) || !ft_strncmp(*inp, "pwd", 4) \
	|| !ft_strncmp(*inp, "export", 7) || !ft_strncmp(*inp, "unset", 6) || !ft_strncmp(*inp, "env", 4) \
	|| !ft_strncmp(*inp, "exit", 5))
		return (BUILTIN);
	else if (*inp[0] == '\0')
		return (ZERO);
	return (COMMAND);
}


void handle_sigint(int signum) {
	signum = 2;
	rl_on_new_line();
	rl_replace_line("\n", 0);
    rl_redisplay(); // 변경된 입력 라인 표시
	return ;
}

void handle_sigquit(int signum) {
    if (signum == SIGQUIT)
		return ;
}

void hide_ctrl_char() {
    struct termios term;
    tcgetattr(0, &term);
    term.c_lflag &= ~ECHOCTL;
    tcsetattr(0, TCSANOW, &term);
}


int check_builtin(t_linked_list *cmd_list)
{
	t_node	*curr_cmd;

	curr_cmd = cmd_list -> head -> next;
	while (cmd_list -> head != curr_cmd)
	{
		if (curr_cmd -> type == BUILTIN)
		{
			if (!ft_strncmp(curr_cmd -> item, "echo", 5))
				return (1);
			else if (!ft_strncmp(curr_cmd -> item, "pwd", 4))
				return (2);
			else if (!ft_strncmp(curr_cmd -> item, "exit", 5))
				return (3);
			else if (!ft_strncmp(curr_cmd -> item, "export", 7))
				return (4);
			else if (!ft_strncmp(curr_cmd -> item, "env", 4))
				return (5);
			else if (!ft_strncmp(curr_cmd -> item, "unset", 6))
				return (6);
			else if (!ft_strncmp(curr_cmd -> item, "cd", 3))
				return (7);
		}
		curr_cmd = curr_cmd -> next;
	}
	return (0);
}

void	bulitin_set_redirection(int flag, char *name)
{
	int fd;
	if (flag == 1)
	{
		fd = open(name, O_RDONLY);
		if (fd == -1)
			error(0, NULL);
		if (dup2(fd, STDIN) == -1)
			error (0, NULL);
	}
	else if (flag == 2)
	{
		fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1)
			error(0, NULL);
		if (dup2(fd, STDOUT) == -1)
			error (0, NULL);
	}
	else if (flag == 3)
	{
		fd = open(name, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd == -1)
			error(0, NULL);
		if (dup2(fd, STDOUT) == -1)
			error(0, NULL);
	}
}

void bulitin_find_redirection(t_linked_list *cmd_list)
{
	t_node *node;

	node = cmd_list -> head -> next;
	while (node != cmd_list -> head)
	{
		if (node -> type == REDIRECTING_INPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			bulitin_set_redirection(1, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		else if (node -> type == REDIRECTING_APPEND_OUTPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			bulitin_set_redirection(3, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		else if(node -> type == REDIRECTING_OUTPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			bulitin_set_redirection(2, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		node = node -> next;
	}
}

void start_builtin(t_linked_list *cmd_list, t_linked_list *env_list, t_linked_list *export_list, int flag)
{
	int save_input;
	int	save_output;
	save_input = dup(STDIN);
	save_output = dup(STDOUT);
	bulitin_find_redirection(cmd_list);
	if (flag == 1)
		ft_echo(cmd_list);
	else if (flag == 2)
		ft_pwd(cmd_list);
	else if (flag == 3)
		ft_exit(cmd_list);
	else if (flag == 4)
		ft_export(cmd_list, env_list, export_list);
	else if (flag == 5)
		ft_env(cmd_list, env_list);
	else if (flag == 6)
		ft_unset(cmd_list, env_list);
	else if (flag == 7)
		ft_cd(cmd_list, env_list);
	dup2(save_input, STDIN);
	dup2(save_output, STDOUT);
	close (save_input);
	close (save_output);
}

void parse_envp(char **env, t_linked_list *env_list)
{
	int   	i;
  	int   	j;
	int		k;
	char 	*key;
	char 	*value;
	t_node *node;

	i = 0;
  while (env[i])
  {
	j = 0;
    key = malloc(sizeof(char) * count_start_to_equals(env[i]));
    value = malloc (sizeof(char) * (int) ft_strlen(env[i]) - count_start_to_equals(env[i]));
	while (env[i][j] && env[i][j] != '=')
	{
		key[j] = env[i][j];
		j++; 
	}
	j++;
	k = 0;
	while (env[i][j])
	{
		value[k] = env[i][j];
		j++;
		k++;
	}
	node = make_new_node(value);
	node -> key = key;
	add_last(env_list, node);
	i++;
  }
}

void	expand_dollar_to_environ(t_linked_list *cmd_list, t_linked_list *env_list)
{
	t_node	*node;
	char	*tmp;

	node = cmd_list -> head -> next;
	while (node != cmd_list -> head)
	{
		if (node -> type == DOLLAR)
		{
			tmp = node -> item;
			node -> item++;
			node -> item = find_environ(env_list, node -> item);
			free(node -> item);
			break ;
		}
		node = node -> next;
	}
}

void	here_doc_input(t_linked_list *cmd_list, int cnt, t_node *limiter_node)
{
	int		i;
	char	*id;
	char	*tmp;

	i = 0;
	while (1)
	{
		id = ft_itoa(i);
		tmp = ft_strjoin("minishell_heredoc", id);
		cmd_list -> here_doc_name[cnt] = ft_strjoin ("/tmp/", tmp);
		free (tmp);
		free(id);
		if (access(cmd_list -> here_doc_name[cnt], F_OK) != 0)
			break ;
		free(cmd_list -> here_doc_name[cnt]);
		i++;
	}
	cmd_list -> here_doc_fd[cnt] = open(cmd_list -> here_doc_name[cnt], \
	O_WRONLY | O_CREAT | O_TRUNC, 0644);
	while (1)
	{
		ft_printf ("> ");
		tmp = get_next_line(STDIN);
		if (tmp == NULL)
			break ;
		if (ft_strncmp(limiter_node -> item, tmp, \
		(unsigned int)ft_strlen(limiter_node -> item)) == 0 && \
		tmp[ft_strlen(limiter_node -> item)] == '\n')
		{
			free(tmp);
			break ;
		}
		ft_putstr_fd(tmp, cmd_list -> here_doc_fd[cnt]);
		free(tmp);
	}
	close (cmd_list -> here_doc_fd[cnt]);
	free (limiter_node -> item);
	limiter_node -> item = cmd_list -> here_doc_name[cnt];
}

void unlink_here_doc(t_linked_list *cmd_list, int num)
{
	int i;

	i = 0;
	while (i < num)
	{
		unlink(cmd_list -> here_doc_name[i]);
		++i;
	}
}

int	here_doc_check(t_linked_list *cmd_list)
{
	t_node	*node;
	int		cnt;

	cmd_list -> here_doc_name = malloc (sizeof(char *) * \
	cmd_list -> here_doc_num);
	cmd_list -> here_doc_fd = malloc (sizeof (int) * cmd_list -> here_doc_num);
	node = cmd_list -> head -> next;
	cnt = 0;
	while (node != cmd_list -> head)
	{
		if (node -> type == HERE_DOC)
		{
			if (node -> next -> type != REDIRECTING_FILE)
			{
				ft_putstr_fd("mongshell : syntax error redirection\n", 2);
				unlink_here_doc (cmd_list, cnt);
				return (1);
			}
			here_doc_input(cmd_list, cnt, node -> next);
			free(node -> item);
			node -> item = ft_strdup("<");
			node -> type = REDIRECTING_INPUT;
			++cnt;
			node = node -> next;
		}
		node = node -> next;
	}
	return (0);
}

void a(void)
{
	system("leaks minishell");
}
int main(int argc, char **argv, char **env) 
{
	t_linked_list	*cmd_list;
	t_linked_list *env_list;
	t_linked_list *export_list;

	char 			**token;
	int				*token_combine;
	int				builtin;

	env_list = make_new_list();
	export_list = make_new_list();
	if (argc != 1)
	{
		ft_putstr_fd("argc error\n", 2);
		exit (1);
	}
	mongshell_image_print();
	hide_ctrl_char();
	parse_envp(env, env_list);
	parse_envp(env, export_list);
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, handle_sigquit);
    while (1)
    {
		atexit(a);
    	char *cmd;
    	cmd = readline("mongshell-1.0$ ");
    	if (!cmd)
    		exit(0);
    	add_history(cmd);
    	token = cut_character_array(cmd, &token_combine);
    	if (token == NULL)
    		continue ;
    	cmd_list = parse_cmd(token, env_list, token_combine);
		free(token_combine);
		if (cmd_list -> redirection_num != cmd_list -> redirection_file_num)
		{
			ft_putstr_fd("syntax error\n", 2);
			exit_status = 127;
			continue ;
		}
		if (cmd_list -> command_num == 0)
			continue;
    	builtin = check_builtin(cmd_list);
		arrange_export_list(export_list);
		if (here_doc_check(cmd_list) == 1)
			continue ;
    if (builtin && cmd_list->command_num == 1)
    	start_builtin(cmd_list, env_list, export_list, builtin); // 리다이렉션 추가
    else
		{
			env = convert_linked_list_to_array(env_list);
      cmd_start (argv, env, cmd_list, env_list, export_list);
			free_two_dimension_array(env, env_list -> size);
		}
		unlink_here_doc(cmd_list, cmd_list -> here_doc_num);
		free_two_dimension_array(token, count_word(cmd) + 1);
		delete_cmd_list(cmd_list);
	}
    exit (0);
}
