/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_expend.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/12 20:21:20 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/13 16:16:07 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int dollar_expend_in_double_quote(char **inp, t_linked_list *env_list, int i, int dollar_flag)
{
	int start;
	int	dollar_size;
	char *prev_str;
	char *dollar_str;
	char *temp;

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
			temp = ft_strdup(find_environ(env_list, dollar_str, 0));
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

t_node *dollar_expend(char **inp, t_linked_list *cmd_list, int *is_args, int i)
{
	t_node	*node;
	char	**dollar_split_arr;

	dollar_split_arr = ft_split(inp[i], ' ');
	int j = 0;
	while (dollar_split_arr && dollar_split_arr[j])
	{
		node = make_new_node(dollar_split_arr[j]);
		node -> type = brand_type_append_after(dollar_split_arr[j], *is_args);
		if (dollar_split_arr[j + 1] == NULL)
			return (node);
		add_last(cmd_list, node);
		++j;
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			*is_args = 1;
			cmd_list -> command_num += 1;
		}
	}
	node = make_new_node(ft_strdup(" "));
	return (node);
}

t_node *dollar_expend_append(char **inp, t_linked_list *cmd_list, int *is_args, int i)
{
	t_node	*node;
	char	**dollar_split_arr;

	dollar_split_arr = ft_split(inp[i + 1], ' ');
	int j = 0;
	while (dollar_split_arr && dollar_split_arr[j])
	{
		node = make_new_node(dollar_split_arr[j]);
		if (j == 0)
		{
			node -> item = ft_strjoin(inp[i], dollar_split_arr[j]);
			free (inp[i]);
			inp[i] = node -> item;
		}
		node -> type = brand_type_append_after(dollar_split_arr[j], *is_args);
		if (dollar_split_arr[j + 1] == NULL)
			return (node);
		add_last(cmd_list, node);
		++j;
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			*is_args = 1;
			cmd_list -> command_num += 1;
		}
	}
	node = make_new_node(inp[i]);
	return (node);
}

t_linked_list	*parse_cmd(char **inp, t_linked_list *env_list, int *token_combine)
{
	int				i;
	int				is_args;
	t_linked_list	*cmd_list;
	t_node			*node;

	i = 0;
	is_args = 0;
	cmd_list = make_new_list();
	while (inp[i])
	{
		node = make_new_node(inp[i]);
		node -> type = brand_type(&inp[i], is_args, env_list, cmd_list);
		if (node -> type == REDIRECTING_INPUT || node -> type == REDIRECTING_OUTPUT || \
		node -> type == REDIRECTING_APPEND_OUTPUT || node -> type == HERE_DOC)
			cmd_list -> redirection_num++;
		else if (node -> type == REDIRECTING_FILE)
			cmd_list -> redirection_file_num++;
		node -> item = inp[i];
		if (node -> type == DOLLAR)
		{
			free (node);
			node = dollar_expend(inp, cmd_list, &is_args, i);
			free(inp[i]);
			inp[i] = node -> item;
		}
		while (inp[i + 1] &&token_combine[i] == token_combine[i + 1])
		{
			node -> type = brand_type(&inp[i + 1], is_args, env_list, cmd_list);
			if (node -> type == DOLLAR)
			{
				free (node);
				node = dollar_expend_append(inp, cmd_list, &is_args, i);
				++i;
				continue ;
			}
			node -> item = ft_strjoin(node -> item, inp[i + 1]);
			node -> type = brand_type_append_after(node -> item, is_args);
			i++;
			free (inp[i]);
			inp[i] = node -> item;
		}
		i++;
		add_last(cmd_list, node);
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			is_args = 1;
			cmd_list -> command_num += 1;
		}
		else if (node -> type == HERE_DOC)
			cmd_list -> here_doc_num += 1;
		else if (node -> type == PIPE)
			is_args = 0;
	}
	return (cmd_list);
}
