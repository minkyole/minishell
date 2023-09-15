/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/15 16:34:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/15 16:34:51 by minkyole         ###   ########.fr       */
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
