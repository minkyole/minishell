/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_expend2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 21:17:18 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/13 21:17:19 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	current_dollar_expend_in_double_quote(int start, int *i, \
char **inp, t_linked_list *env_list)
{
	char	*temp;
	char	*dollar_str;
	int		dollar_size;
	char	*prev_str;

	prev_str = malloc (start + 1);
	ft_memcpy(prev_str, *inp, start);
	dollar_str = malloc (*i - start);
	ft_memcpy(dollar_str, &(*inp)[start + 1], *i - start - 1);
	temp = ft_strdup(find_environ(env_list, dollar_str, 0));
	dollar_size = ft_strlen(temp);
	free(dollar_str);
	dollar_str = temp;
	temp = ft_strjoin(prev_str, dollar_str);
	free (dollar_str);
	free(prev_str);
	dollar_str = temp;
	temp = ft_strjoin(dollar_str, &(*inp)[*i]);
	free (dollar_str);
	free (*inp);
	*inp = temp;
	*i = *i - (*i - start - dollar_size) - 1;
}

int	dollar_expend_in_double_quote(char **inp, \
t_linked_list *env_list, int i, int dollar_flag)
{
	int		start;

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
			current_dollar_expend_in_double_quote(start, &i, inp, env_list);
		}
		if ((*inp)[i] == '\0')
			break ;
		i++;
	}
	return (dollar_flag);
}

t_node	*dollar_expend(char **inp, t_linked_list *cmd_list, int *is_args, int i)
{
	t_node	*node;
	char	**dollar_split_arr;
	int		j;

	dollar_split_arr = ft_split(inp[i], ' ');
	j = 0;
	while (dollar_split_arr && dollar_split_arr[j])
	{
		node = make_new_node(dollar_split_arr[j]);
		node -> type = brand_type_append_after(dollar_split_arr[j], *is_args);
		if (dollar_split_arr[j + 1] == NULL)
		{
			dollar_split_free(dollar_split_arr);
			return (node);
		}
		add_last(cmd_list, node);
		++j;
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			*is_args = 1;
			cmd_list -> command_num += 1;
		}
	}
	free (inp[i]);
	node = make_new_node(ft_strdup(" "));
	return (node);
}

void	dollar_expend_append(char **inp, t_linked_list *cmd_list, \
t_parser *parser, int j)
{
	char	**dollar_split_arr;

	dollar_split_arr = ft_split(inp[parser->i + 1], ' ');
	while (dollar_split_arr && dollar_split_arr[++j])
	{
		parser->node = make_new_node(dollar_split_arr[j]);
		if (j == 0)
		{
			parser->node -> item = ft_strjoin(inp[parser->i], \
			dollar_split_arr[j]);
			free (inp[parser->i]);
			inp[parser->i] = parser->node -> item;
		}
		parser->node -> type = brand_type_append_after(dollar_split_arr[j], \
		parser->is_args);
		if (dollar_split_arr[j + 1] == NULL)
		{
			if (j == 0)
				free (dollar_split_arr[0]);
			dollar_split_free(dollar_split_arr);
			free(inp[parser->i + 1]);
			inp[parser->i + 1] = parser->node->item;
			return ;
		}
		add_last(cmd_list, parser->node);
		if (parser->node -> type == COMMAND || parser->node -> type == BUILTIN)
		{
			parser->is_args = 1;
			cmd_list -> command_num += 1;
		}
	}
	free_two_dimension_array_str(dollar_split_arr);
	parser->node = make_new_node(inp[parser->i]);
}

void	redirection_check(t_node *node, t_linked_list *cmd_list)
{
	if (node -> type == REDIRECTING_INPUT || node -> type == \
	REDIRECTING_OUTPUT || node -> type == \
	REDIRECTING_APPEND_OUTPUT || node -> type == HERE_DOC)
		cmd_list -> redirection_num++;
	else if (node -> type == REDIRECTING_FILE)
		cmd_list -> redirection_file_num++;
}
