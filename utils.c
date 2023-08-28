/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 14:02:08 by minjeon2          #+#    #+#             */
/*   Updated: 2023/08/28 15:57:10 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_two_dimension_array(char **str, int n)
{
	int	i;

	i = -1;
	while (++i < n)
		free(str[i]);
	free(str);
}

int max(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}