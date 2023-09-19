/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cut2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 21:15:43 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 16:17:03 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

void	cut_space_or_stock(t_parser *parser, char *inp, int **token_combine)
{
	if ((parser->flag == 1 && inp[parser->i] == ' ') || (parser->flag == 2 && \
	(inp[parser->i] == ' ' || inp[parser->i] == '\'' || \
	inp[parser->i] == '\"' || inp[parser->i] == '<' || \
	inp[parser->i] == '>' || inp[parser->i] == '|')))
	{
		(*token_combine)[parser->return_idx] = parser->combine_cnt;
		parser->return_value[parser->return_idx++] = \
		cut_charactor_space(inp, parser->start, parser->i);
		parser->flag = 0;
		while (inp[parser->i] == ' ')
		{
			parser->i++;
			parser->combine_cnt++;
		}
	}
}

int	cut_heredoc_append(t_parser *parser, char *inp, int **token_combine)
{
	if (!(inp[parser->i + 1] != '\0' && \
	(!ft_memcmp(&inp[parser->i], "<<", 2) || \
	!ft_memcmp(&inp[parser->i], ">>", 2))))
		return (0);
	if (parser->flag == 2)
	{
		(*token_combine)[parser->return_idx] = parser->combine_cnt;
		parser->return_value[parser->return_idx++] = \
		cut_charactor_space(inp, parser->start, parser->i);
	}
	parser->flag = 0;
	parser->combine_cnt++;
	(*token_combine)[parser->return_idx] = parser->combine_cnt;
	if (!ft_memcmp(&inp[parser->i], "<<", 2))
		parser->return_value[parser->return_idx++] = ft_strdup("<<");
	if (!ft_memcmp(&inp[parser->i], ">>", 2))
		parser->return_value[parser->return_idx++] = ft_strdup(">>");
	parser->i += 2;
	while (inp[parser->i] == ' ')
		parser->i++;
	parser->combine_cnt++;
	parser->flag = 1;
	parser->start = parser->i;
	return (1);
}

int	cut_dollar(t_parser *parser, char *inp, int **token_combine)
{
	if (!(parser->flag == 2 && inp[parser->i] == '$'))
		return (0);
	(*token_combine)[parser->return_idx] = parser->combine_cnt;
	parser->return_value[parser->return_idx++] = \
	cut_charactor_space(inp, parser->start, parser->i);
	parser->start = parser->i;
	parser->i++;
	parser->flag = 2;
	return (1);
}

void	cut_stock_and_return_value_set(t_parser *parser, \
char *inp, int **token_combine)
{
	if (parser->flag == 2 && parser->start != parser->i)
	{
		(*token_combine)[parser->return_idx] = parser->combine_cnt;
		parser->return_value[parser->return_idx++] = \
		cut_charactor_space(inp, parser->start, parser->i);
	}
	parser->return_value[parser->return_idx] = 0;
}
