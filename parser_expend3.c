/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_expend3.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/15 19:07:36 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/15 19:07:38 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	first_dollar_expend_append(t_parser *parser, char **dollar_split_arr, \
char **inp, int j)
{
	parser->node -> item = ft_strjoin(inp[parser->i], \
	dollar_split_arr[j]);
	free (inp[parser->i]);
	inp[parser->i] = parser->node -> item;
}

void	reset_arg(t_parser *parser, char **dollar_split_arr, \
char **inp, int j)
{
	if (j == 0)
		free (dollar_split_arr[0]);
	dollar_split_free(dollar_split_arr);
	free(inp[parser->i + 1]);
	inp[parser->i + 1] = parser->node->item;
}
