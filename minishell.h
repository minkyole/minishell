/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/24 16:04:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 20:34:59 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/wait.h>
# include "libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <sys/stat.h>

# define ZERO 0
# define BUILTIN 1
# define ARGS 2
# define ADDRESS 3
# define DOUBLE_QUOTE_STR 4
# define SINGLE_QUOTE_STR 5
# define PIPE 6
# define COMMAND 7
# define REDIRECTING_INPUT 8
# define REDIRECTING_OUTPUT 9
# define REDIRECTING_APPEND_OUTPUT 10
# define HERE_DOC 11
# define DOLLAR 12
# define CHECK_EXIT_STATUS 13
# define REDIRECTING_FILE 14
# define HEAD 14

# define READ 0
# define WRITE 1

# define STDIN 0
# define STDOUT 1
# define STDERR 2

# define CMD_LIST 0
# define ENV_LIST 1
# define EXPORT_LIST 2

# include <termios.h>
# include <stdlib.h>
# include <unistd.h>
# include <dirent.h>

typedef struct s_node
{
	struct s_node	*next;
	struct s_node	*prev;
	char			*item;
	int				type;
	char			*key;
}	t_node;

typedef struct s_linked_list
{
	t_node	*head;
	int		size;
	int		command_num;
	int		redirection_num;
	int		redirection_file_num;
	int		here_doc_num;
	int		pipe_num;
	char	**here_doc_name;
	int		*here_doc_fd;
}	t_linked_list;

typedef struct s_pipex
{
	char	**cmd;
	char	infile;
	char	outfile;
	int		**fildes;
	char	**env;
	char	**argv;
	int		pipe_num;
	char	*path;
	pid_t	pid1;
	pid_t	pid2;
	int		num;
	int		stat_loc;
	int		here_doc;
	int		if_builtin;
	int		path_vaild;
}	t_pipex;

typedef struct s_parser
{
	int				i;
	int				return_idx;
	int				len;
	char			**return_value;
	int				flag;
	int				start;
	int				cnt_word;
	int				combine_cnt;
	int				is_args;
	t_node			*node;
	t_linked_list	*cmd_list;
}	t_parser;

t_linked_list	*make_new_list(void);
t_node			*make_new_node(char *item);
int				add_first(t_linked_list *list, t_node *new_node);
int				add_last(t_linked_list *list, t_node *new_node);
int				print_all(t_linked_list *list);
int				delete_last(t_linked_list *list);
int				delete_first(t_linked_list *list);
char			*get_first(t_linked_list *list);
char			*get_last(t_linked_list *list);
int				count_word(char *str, int i, int count, int flag);
t_linked_list	*parse_cmd(char **inp, t_linked_list *env_list, \
int *token_combine);
char			*cut_charactor_double_quote(int *i, char *inp, int k, int j);
char			*cut_character_single_quote(int *i, char *inp, int k, int j);
int				cut_quote(char c, t_parser *parser, \
char *inp, int **token_combine);
char			*cut_charactor_space(char *inp, int start, int end);
int				cut_in_out_pipe(char c, t_parser *parser, \
char *inp, int **token_combine);
void			cut_space_or_stock(t_parser *parser, char *inp, \
int **token_combine);
int				cut_heredoc_append(t_parser *parser, char *inp, \
int **token_combine);
int				cut_dollar(t_parser *parser, char *inp, int **token_combine);
void			cut_stock_and_return_value_set(t_parser *parser, \
char *inp, int **token_combine);
void			free_two_dimension_array(char **str, int n);
char			**cut_character_array(char *inp, int **token_combine);
int				brand_type(char **inp, int is_args, \
t_linked_list *env_list, t_linked_list *cmd_list);
int				brand_type_append_after(char *inp, int is_args, \
t_linked_list *cmd_list);
void			mongshell_image_print(void);
void			execve_start_first(t_pipex *pipex, char **env, \
t_linked_list *list[3]);
void			execve_start_last(t_pipex *pipex, char **env, \
t_linked_list *list[3]);
void			execve_start_cmd(t_pipex *pipex, char **env, \
t_linked_list *list[3]);
void			execve_start_only_one(t_pipex *pipex, char **env, \
t_linked_list *cmd_list);
void			set_redirection(t_pipex *pipex, int flag, char *name);
void			error(int flag, char *name);
int				check_path(t_pipex *pipex);
char			*where_command_in_path(t_pipex *pipex);
void			fork_process(t_pipex *pipex, char **env, \
t_linked_list *list[3]);
void			free_pipe(t_pipex *pipex);
void			close_pipe(t_pipex *pipex, int flag);
void			init_pipe(t_pipex *pipex);
void			fork_start(t_pipex *pipex, char **env);
void			cmd_start(char **argv, t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list);
int				max(int a, int b);
int				ft_echo(t_linked_list *linked_list);
int				ft_pwd(t_linked_list *linked_list);
int				ft_exit(t_linked_list *linked_list);
int				ft_export(t_linked_list *linked_list, t_linked_list *env_list, \
t_linked_list *export_list, t_node *node);
void			add_environ(t_linked_list *linked_list, char *key, char *value);
void			delete_environ(t_linked_list *linked_list, char *key);
void			print_environ(t_linked_list *linked_list);
int				ft_env(t_linked_list *cmd_list, t_linked_list *env_list);
int				ft_unset(t_linked_list *cmd_list, t_linked_list *env_list, \
t_linked_list *export_list);
void			start_builtin(t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list, int flag);
void			delete_all(t_linked_list *list);
int				ft_cd(t_linked_list *cmd_list, t_linked_list *env_list);
int				count_start_to_equals(char *env);
void			print_export(t_linked_list *linked_list);
void			swap_nodes(t_node *node1, t_node *node2);
void			arrange_export_list(t_linked_list *export_list);
void			delete_curr_node(t_linked_list *linked_list, t_node *node);
void			find_redirection(t_linked_list *cmd_list, t_pipex *pipex);
void			here_doc_input(t_linked_list *cmd_list, int cnt, \
t_node *limiter_node);
char			**convert_linked_list_to_array(t_linked_list *linked_list);
void			delete_cmd_list(t_linked_list *linked_list, int flag);
void			add_after_curr_node(t_linked_list *linked_list, \
t_node *curr_node, char *new_item);
void			print_environ(t_linked_list *linked_list);
t_node			*copy_node(t_node *node);
void			delete_nodes(t_linked_list *cmd_list);
void			pipex_array_reset(t_pipex *pipex, t_linked_list *cmd_list);
void			find_redirection(t_linked_list *cmd_list, t_pipex *pipex);
int				return_builtin_num(t_node *curr_cmd);
char			*find_environ(t_linked_list *linked_list, char *key, \
int return_key);
int				check_builtin(t_linked_list *cmd_list);
void			bulitin_set_redirection(int flag, char *name);
void			excute_builtin(t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list, int flag);
void			bulitin_find_redirection(t_linked_list *cmd_list);
int				check_argc(int argc);
int				is_valid_redirection_num(t_linked_list *cmd_list);
void			hide_ctrl_char(void);
void			here_doc_check(t_linked_list *cmd_list);
void			unlink_here_doc(t_linked_list *cmd_list, int num);
void			parse_envp(char **env, t_linked_list *env_list);
t_linked_list	*parse_input(char *cmd, t_linked_list *env_list);
int				brand_type_with_double_quote(char **inp, \
t_linked_list *env_list, t_linked_list *cmd_list);
int				dollar_expend_in_double_quote(char **inp, \
t_linked_list *env_list, int i, int dollar_flag);
void			current_dollar_expend_in_double_quote(int start, int *i, \
char **inp, t_linked_list *env_list);
t_node			*dollar_expend(char **inp, t_linked_list *cmd_list, \
int *is_args, int i);
void			dollar_expend_append(char **inp, t_linked_list *cmd_list, \
t_parser *parser, int j);
void			redirection_check(t_node *node, t_linked_list *cmd_list);
int				check_validate(int argc);
void			set_export_and_env_list(t_linked_list *export_list, \
t_linked_list *env_list, char **env);
void			set_export_and_env_list(t_linked_list *export_list, \
t_linked_list *env_list, char **env);
int				is_only_include_alpha(char *inp, int is_export);
int				add_env_node_to_list(char *env, \
t_linked_list *export_list, t_linked_list *env_list);
void			excute_command(char **argv, t_linked_list *cmd_list, \
t_linked_list *env_list, t_linked_list *export_list);
t_node			*find_node_by_idx(t_linked_list *export_list, int idx);
void			wait_pid(t_pipex *pipex, pid_t *pid_arr);
void			check_exit_args(t_node *node);
void			free_two_dimension_array_str(char **str);
void			dollar_split_free(char **str);
void			brand_type_with_exit_status(char **inp, \
t_linked_list *cmd_list);
void			first_dollar_expend_append(t_parser *parser, \
char **dollar_split_arr, char **inp, int j);
void			reset_arg(t_parser *parser, char **dollar_split_arr, \
char **inp, int j);
int				check_heredoc_append_inout_pipe_dollar(t_parser *parser, \
char *inp, int **token_combine);
int				command_check(t_linked_list *cmd_list, int is_args, char **inp);
t_node			*make_env_node_2(char *key, char *value);
void			check_middle(char *inp, int i, int is_export);
int				is_redirection_file(t_linked_list *cmd_list);
char			*check_command_is_invaild(t_pipex *pipex);
void			delete_while_encounter_head(t_linked_list *linked_list, \
t_node *node);
void			delete_export_env(t_linked_list *export_list, \
t_linked_list *env_list, char *key);
void			handle_sigint_while_cat(int signum);
int				calc_equal_to_end(char *env);
void			print_exit_error(t_node *node);
int				delete_first_not_free_item(t_linked_list *list);
extern int				g_exit_status;
#endif
