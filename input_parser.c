/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:05 by minjeon2          #+#    #+#             */
/*   Updated: 2023/09/11 16:27:34 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*cut_character_single_quote(int *i, char *inp, int k, int j)
{
	char	*tmp;

	while (inp[j] && inp[j] != '\'')
		j++;
	tmp = (char *) malloc (sizeof (char) * j - *i + 1);
	if (!tmp)
		exit (1);
	tmp[0] = inp[*i];
	j = *i + 1;
	while (1)
	{
		tmp[k++] = inp[j];
		if (inp[j] && inp[j] == '\'')
		{
			j++;
			break ;
		}
		if (inp[j] == '\0')
			return (NULL);
		j++;
	}
	tmp[k] = '\0';
	*i = j;
	return (tmp);
}

char	*cut_charactor_double_quote(int *i, char *inp, int k, int j)
{
	char	*tmp;

	while (inp[j] && inp[j] != '\"')
		j++;
	tmp = (char *) malloc (sizeof (char) * j - *i + 1);
	if (!tmp)
		exit (1);
	tmp[0] = inp[*i];
	j = *i + 1;
	while (1)
	{
		tmp[k++] = inp[j];
		if (inp[j] && inp[j] == '\"')
		{
			j++;
			break ;
		}
		if (inp[j] == '\0')
			return (NULL);
		j++;
	}
	tmp[k] = '\0';
	*i = j;
	return (tmp);
}

char	*cut_charactor_space(char *inp, int start, int end)
{
	char	*temp;
	int		i;

	i = -1;
	temp = malloc(end - start + 1);
	if (!temp)
		exit (1);
	while (start <= end)
	{
		temp[++i] = inp[start];
		start++;
	}
	temp[i] = '\0';
	return (temp);
}

int	cut_in_out_pipe(char c, t_parser *parser, \
char *inp, int **token_combine)
{
	if (!(inp[parser->i] == '>' || inp[parser->i] == '<' || \
	inp[parser->i] == '|'))
		return (0);
	parser->combine_cnt++;
	(*token_combine)[parser->return_idx] = parser->combine_cnt;
	if (c == '<')
		parser->return_value[parser->return_idx++] = ft_strdup("<");
	else if (c == '>')
		parser->return_value[parser->return_idx++] = ft_strdup(">");
	else if (c == '|')
		parser->return_value[parser->return_idx++] = ft_strdup("|");
	parser->i++;
	while (inp[parser->i] == ' ')
		parser->i++;
	parser->combine_cnt++;
	parser->start = parser->i;
	return (1);
}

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

int	cut_quote(char c, t_parser *parser, \
char *inp, int **token_combine)
{
	if (!(inp[parser->i] == '\'' || inp[parser->i] == '\"'))
		return (0);
	(*token_combine)[parser->return_idx] = parser->combine_cnt;
	if (c == '\'')
		parser->return_value[parser->return_idx++] = \
		cut_character_single_quote(&parser->i, inp, 1, parser->i + 1);
	else if (c == '\"')
		parser->return_value[parser->return_idx++] = \
		cut_charactor_double_quote(&parser->i, inp, 1, parser->i + 1);
	if (parser->return_value[parser->return_idx - 1] == NULL)
	{
		ft_putstr_fd("not close quote\n", 2);
		free_two_dimension_array(parser->return_value, parser->cnt_word + 1);
		return (1);
	}
	while (inp[parser->i] == ' ')
	{
		parser->i++;
		parser->combine_cnt++;
	}
	parser->flag = 1;
	parser->start = parser->i--;
	return (0);
}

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

void	cut_dollar(t_parser *parser, char *inp, int **token_combine)
{
	(*token_combine)[parser->return_idx] = parser->combine_cnt;
	parser->return_value[parser->return_idx++] = \
	cut_charactor_space(inp, parser->start, parser->i);
	parser->start = parser->i;
	parser->flag = 2;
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
		if (cut_heredoc_append(&parser, inp, token_combine))
			continue ;
		else if (parser.flag == 2 && inp[parser.i] == '$')
			cut_dollar(&parser, inp, token_combine);
		else if (cut_in_out_pipe(inp[parser.i], &parser, inp, token_combine))
			continue ;
		else if (cut_quote(inp[parser.i], &parser, inp, token_combine))
			return (NULL);
		else if (parser.flag == 0 && inp[parser.i] == ' ')
			parser.combine_cnt++;
		else
			flag_start_set(&parser);
		parser.i++;
	}
	cut_stock_and_return_value_set(&parser, inp, token_combine);
	return (parser.return_value);
}
