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

// int brand_type(char *inp, int *is_double_quote_opened, int *is_single_quote_opened)
// {
//     if (!*is_double_quote_opened && !*is_single_quote_opened)
//     {
//         if (!ft_strncmp(inp, "echo", 5) || !ft_strncmp(inp, "cd", 3) || !ft_strncmp(inp, "pwd", 4) \
//         || !ft_strncmp(inp, "export", 7) || !ft_strncmp(inp, "unset", 6) || !ft_strncmp(inp, "env", 4) \
//         || !ft_strncmp(inp, "exit", 5))
//             return (1);
//         if(inp[0] == '-')
//             return (2);
//         if (ft_strncmp(inp, "/", 1) == 0 || \
//         ft_strncmp(inp, "./", 2) == 0 || \
//         ft_strncmp(inp, "../", 3) == 0)
//             return (3);
//         if (inp[0] == '|')
//             return (6);
//     }
//     if (*is_double_quote_opened || *is_single_quote_opened)
//         return (7);
//     if(inp[0] == '\"')
//     {
//         *is_double_quote_opened = !*is_double_quote_opened;
//         return (4);
//     }
//     if (!inp[0] == '\"'  && *is_double_quote_opened)
//     {

//     }
//     if(inp[0] == '\'')
//     {
//         *is_single_quote_opened = !*is_single_quote_opened;
//         return (5);
//     }
//     return (8);
// }

t_linked_list    *parse_cmd(char **inp)
{
    int i;
    int j;
    int is_double_quote_opened;
    int is_single_quote_opened;
    t_linked_list   *cmd_list;
    t_node          *node;

    i = 0;
    j = 0;
    is_double_quote_opened = 0;
    is_single_quote_opened = 0;
    cmd_list = make_new_list();
    while (inp[i])
    {
        node = make_new_node(inp[i]);
        // node -> type = brand_type(inp[i], &is_double_quote_opened, &is_single_quote_opened);
        add_last(cmd_list, node);
        i++;
    }
    return (cmd_list);
}


char *cut_character_single_quote(int *i, char *inp)
{
    int     j;
    char    *tmp;
    int     k;

    j = *i + 1;
    k = 1;
    while (inp[j] && inp[j] != '\'')
        j++;
    tmp = (char *) malloc (sizeof (char) * j - *i + 1);
	if (!tmp)
		exit (1);
	tmp[0] = inp[*i];
    j = *i + 1;
    while (1)
    {
        tmp[k] = inp[j];
		if (inp[j] && inp[j] == '\'')
		{
			k++;
			j++;
			break;
		}
		if (inp[j] == '\0')
		{
			ft_putstr_fd("not close quote\n", 2);
			return (NULL);
		}
        k++;
        j++;
    }
	tmp[k] = '\0';
	*i = j;
	return (tmp);
}


char *cut_charactor_double_quote(int *i, char *inp)
{
    int     j;
    char    *tmp;
    int     k;

    j = *i + 1;
	k = 1;
    while (inp[j] && inp[j] != '\"')
        j++;
    tmp = (char *) malloc (sizeof (char) * j - *i + 1);
	if (!tmp)
		exit (1);
	tmp[0] = inp[*i];
    j = *i + 1;
    while (1)
    {
        tmp[k] = inp[j];
		if (inp[j] && inp[j] == '\"')
		{
			k++;
			j++;
			break;
		}
		if (inp[j] == '\0')
		{
			ft_putstr_fd("not close quote\n", 2);
			return (NULL);
		}
        k++;
		j++;
    }
	tmp[k] = '\0';
	*i = j;
	return (tmp);
}

char *cut_charactor_space(char *inp, int start, int end)
{
	char *temp;
	int i;

	i = -1;
	temp = malloc(end - start + 1);
	if (!temp)
		exit (1);
	while (start <=end)
	{
		temp[++i] = inp[start];
		start++;
	}
	temp[i] = '\0';
	return (temp);
}

void	two_demention_free(char **str, int n)
{
	int	i;

	i = -1;
	while (++i < n)
		free(str[i]);
	free(str);
}

char **cut_character_array(char *inp)
{
    int i = 0;
    int return_idx = 0;
    int len = ft_strlen(inp);
    char **return_value;
	int	flag = 1;
	int	start;
	int	cnt_word;

	start = 0;
	cnt_word = count_word(inp);
	if (cnt_word == 0)
		return (NULL);
    return_value = malloc((cnt_word + 1) * sizeof (char *));
	while (inp[i] == ' ')
		i++;
    while (i < len)
    {
		if ((flag == 2 && inp[i] == ' ') || (flag == 2 && inp[i] == '\'') || \
		(flag == 2  && inp[i] == '\"') || (flag == 1 && inp[i] == ' '))
		{
			return_value[return_idx++] = cut_charactor_space(inp, start, i);
			flag = 0;
			while (inp[i] == ' ')
				i++;
		}
        if (inp[i] == '\'')
		{
            return_value[return_idx++] = cut_character_single_quote(&i, inp);
			if (return_value[return_idx - 1] == NULL)
			{
				two_demention_free(return_value, cnt_word + 1);
				return (NULL);
			}
			while (inp[i] == ' ')
				i++;
			flag = 1;
			start = i--;
		}
		else if (inp[i] == '\"')
		{
        	return_value[return_idx++] = cut_charactor_double_quote(&i, inp);
			if (return_value[return_idx - 1] == NULL)
			{
				two_demention_free(return_value, cnt_word + 1);
				return (NULL);
			}
			flag = 1;
			while (inp[i] == ' ')
				i++;
			start = i--;
		}
		else
		{
			if (flag == 1)
				flag = 2;
			if (flag == 0)
			{
				flag = 2;
				start = i;
			}
		}
		i++;
    }
	if (flag == 2 && start != i)
		return_value[return_idx++] = cut_charactor_space(inp, start, i);
	return_value[return_idx] = 0;
	return (return_value);
}

int	count_word(char *str)
{
	int	i;
    int count;
    int flag;

	i = 0;
    count = 0;
    flag = 1;
	while (str[i] != '\0')
	{
		if (flag != 3 && str[i] == '\'')
		{
			if (flag == 2)
			{
				count++;
				flag = 1;
                i++;
                continue ;
			}
			flag = 2;
		}
		if (flag != 2 && str[i] == '\"')
		{
			if (flag == 3)
			{
				count++;
				flag = 1;
                i++;
                continue ;
			}
			flag = 3;
		}
		if(flag == 2 || flag == 3)
		{
			i++;
			continue ;
		}
		if (str[i] == ' ')
			flag = 1;
		else
		{
			if (flag == 1)
				count++;
			flag = 0;
		}
		i++;
	}
	if (flag == 2 || flag == 3) // 따움표 안닫힘
		return (-1);
	return (count);
}

void handle_sigint(int signum) {
	signum = 2;
	rl_on_new_line();
	rl_replace_line("\n", 0);
    rl_redisplay(); // 변경된 입력 라인 표시
	return ;
}

void handle_sigquit(int signum) {
    if (signum == SIGQUIT) {

		return ;
    }
}

void hide_ctrl_char() {
    struct termios term;
    tcgetattr(0, &term);
    term.c_lflag &= ~ECHOCTL;
    tcsetattr(0, TCSANOW, &term);
}

int main(void) 
{
	char **token;

	mongshell_image_print();
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, handle_sigquit);
    // t_linked_list   *cmd_list;
    while (1)
    {
		hide_ctrl_char();
    	char *cmd;
        // char **parsed_quote;
        // char *is_quote;
        // char **parsed_cmd;
        cmd = readline("mongshell-1.0$ ");
		if (!cmd)
			exit(0);
        add_history(cmd);

        int i = 0;
		token = cut_character_array(cmd);
		if (token == NULL)
			continue ;
		while (token[i])
		{
			printf("%s\n", token[i]);
			i++;
		}
    //     parsed_quote = ft_split (parsed_quote, '\'');
    //     parsed_cmd = ft_split(cmd, ' ');
    //     cmd_list = parse_cmd(parsed_cmd);
    //     print_all(cmd_list);
    }


    return (0);
}
