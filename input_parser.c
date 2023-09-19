/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:05 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:52 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

int	parser_init(t_parser *parser, char *inp, int **token_combine)
{
	parser->i = 0;
	parser->return_idx = 0;
	parser->flag = 1;
	parser->start = 0;
	parser->combine_cnt = 0;
	parser->len = ft_strlen(inp);
	parser->cnt_word = count_word(inp, -1, 0, 1);
	if (parser->cnt_word == 0)
		return (1);
	parser->return_value = malloc((parser->cnt_word + 1) * sizeof (char *));
	if (parser->return_value == NULL)
		return (1);
	*token_combine = malloc ((parser->cnt_word + 1) * sizeof (int));
	if (*token_combine == NULL)
		return (1);
	while (inp[parser->i] == ' ')
		parser->i++;
	return (0);
}

void	flag_start_set(t_parser *parser)
{
	if (parser->flag == 1)
		parser->flag = 2;
	if (parser->flag == 0)
	{
		parser->flag = 2;
		parser->start = parser->i;
	}
}

int	check_heredoc_append_inout_pipe_dollar(t_parser *parser, char *inp, \
int **token_combine)
{
	if (cut_heredoc_append(parser, inp, token_combine))
		return (1);
	if (cut_in_out_pipe(inp[parser->i], parser, inp, token_combine))
		return (1);
	if (cut_dollar(parser, inp, token_combine))
		return (1);
	return (0);
}

char	**cut_character_array(char *inp, int **token_combine)
{
	t_parser	parser;

	if (parser_init(&parser, inp, token_combine))
		return (NULL);
	while (parser.i < parser.len)
	{
		cut_space_or_stock(&parser, inp, token_combine);
		if (parser.i >= parser.len)
			break ;
		if (check_heredoc_append_inout_pipe_dollar(&parser, inp, token_combine))
			continue ;
		else if (inp[parser.i] == '\'' || inp[parser.i] == '\"')
		{
			if (cut_quote(inp[parser.i], &parser, inp, token_combine))
				return (NULL);
		}
		else if (parser.flag == 0 && inp[parser.i] == ' ')
			parser.combine_cnt++;
		else
			flag_start_set(&parser);
		parser.i++;
	}
	cut_stock_and_return_value_set(&parser, inp, token_combine);
	return (parser.return_value);
}
