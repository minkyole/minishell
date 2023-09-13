/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cut.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/13 21:14:00 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/13 21:14:01 by minkyole         ###   ########.fr       */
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
