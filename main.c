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

int brand_type(char *inp, int *is_double_quote_opened, int *is_single_quote_opened)
{
    if (!*is_double_quote_opened && !*is_single_quote_opened)
    {
        if (!ft_strncmp(inp, "echo", 5) || !ft_strncmp(inp, "cd", 3) || !ft_strncmp(inp, "pwd", 4) \
        || !ft_strncmp(inp, "export", 7) || !ft_strncmp(inp, "unset", 6) || !ft_strncmp(inp, "env", 4) \
        || !ft_strncmp(inp, "exit", 5))
            return (1);
        if(inp[0] == '-')
            return (2);
        if (ft_strncmp(inp, "/", 1) == 0 || \
        ft_strncmp(inp, "./", 2) == 0 || \
        ft_strncmp(inp, "../", 3) == 0)
            return (3);
        if (inp[0] == '|')
            return (6);
    }
    if (*is_double_quote_opened || *is_single_quote_opened)
        return (7);
    if(inp[0] == '\"')
    {
        *is_double_quote_opened = !*is_double_quote_opened;
        return (4);
    }
    if(inp[0] == '\'')
    {
        *is_single_quote_opened = !*is_single_quote_opened;
        return (5);
    }
    return (8);
}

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
        node -> type = brand_type(inp[i], &is_double_quote_opened, &is_single_quote_opened);
        add_last(cmd_list, node);
        i++;
    }
    return (cmd_list);
}

int main() {

	mongshell_image_print();
    t_linked_list   *cmd_list;
    while (1)
    {
        char *cmd;
        char **parsed_cmd;

        cmd = readline("mongshell-1.0$ ");
        add_history(cmd);
        parsed_cmd = ft_split(cmd, ' ');
        cmd_list = parse_cmd(parsed_cmd);
        print_all(cmd_list);
    }

    return (0);
}
