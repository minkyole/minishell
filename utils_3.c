/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/14 16:23:35 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/14 16:23:36 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_two_dimension_array_str(char **str)
{
    int i;

    i = 0;
    if (str == NULL)
        return ;
    while (str[i])
    {
        free(str[i]);
        ++i;
    }
    free(str);
}

void	dollar_split_free(char **str)
{
    int i;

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
