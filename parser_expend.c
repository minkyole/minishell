/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_expend.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/12 20:21:20 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 16:17:06 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	check_type(t_parser *parser)
{
	if (parser->node->type == COMMAND || parser->node->type == BUILTIN)
	{
		parser->is_args = 1;
		parser->cmd_list->command_num += 1;
	}
	else if (parser->node->type == HERE_DOC)
		parser->cmd_list->here_doc_num += 1;
	else if (parser->node->type == PIPE)
		parser->is_args = 0;
}

void	parser_init2(t_parser *parser)
{
	parser->i = 0;
	parser->is_args = 0;
	parser->cmd_list = make_new_list();
}

int	combine_token(t_parser *parser, char **inp, t_linked_list *env_list, \
int *token_combine)
{
	char	*join_temp;

	while (inp[parser->i + 1] && token_combine[parser->i] == \
	token_combine[parser->i + 1])
	{
		parser->node -> type = brand_type(&inp[parser->i + 1], \
		parser->is_args, env_list, parser->cmd_list);
		if (parser->node -> type == DOLLAR)
		{
			free (parser->node);
			dollar_expend_append(inp, parser->cmd_list, parser, -1);
			parser->i++;
			continue ;
		}
		join_temp = ft_strjoin(parser->node->item, inp[parser->i + 1]);
		free (parser->node->item);
		parser->node->item = join_temp;
		parser->node -> type = brand_type_append_after(parser->node->item, \
		parser->is_args, parser->cmd_list);
		free (inp[parser->i + 1]);
		parser->i++;
		inp[parser->i] = parser->node -> item;
	}
	return (0);
}

int	check_dollar(t_parser *parser, char **inp)
{
	if (parser->node -> type == DOLLAR)
	{
		free (parser->node);
		if (inp[parser->i][0] == '\0')
		{
			free (inp[parser->i]);
			parser->i++;
			return (1);
		}
		parser->node = dollar_expend(inp, parser->cmd_list, \
		&parser->is_args, parser->i);
		free(inp[parser->i]);
		inp[parser->i] = parser->node -> item;
	}
	return (0);
}

t_linked_list	*parse_cmd(char **inp, t_linked_list *env_list, \
int *token_combine)
{
	t_parser	parser;

	parser_init2(&parser);
	while (inp[parser.i])
	{
		parser.node = make_new_node(inp[parser.i]);
		parser.node -> type = brand_type(&inp[parser.i], \
		parser.is_args, env_list, parser.cmd_list);
		redirection_check(parser.node, parser.cmd_list);
		parser.node -> item = inp[parser.i];
		if (check_dollar(&parser, inp))
			continue ;
		combine_token(&parser, inp, env_list, token_combine);
		parser.i++;
		add_last(parser.cmd_list, parser.node);
		check_type(&parser);
	}
	return (parser.cmd_list);
}
