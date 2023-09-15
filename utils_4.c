/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/15 16:34:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/15 20:32:56 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	dollar_split_free(char **str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return ;
	while (str[i + 1])
	{
		free(str[i]);
		++i;
	}
	free(str);
}

t_node	*make_env_node_2(char *key, char *value)
{
	t_node	*node;

	node = make_new_node(value);
	node -> key = key;
	return (node);
}
