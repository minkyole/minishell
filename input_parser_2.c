/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_parser_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/12 19:24:40 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 16:16:49 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

int	check_quote(int *flag, char *str, int *i, int *count)
{
	if (*flag != 3 && str[*i] == '\'')
	{
		if (*flag == 2)
		{
			*count += 1;
			*flag = 1;
			return (1);
		}
		*flag = 2;
	}
	if (*flag != 2 && str[*i] == '\"')
	{
		if (*flag == 3)
		{
			*count += 1;
			*flag = 1;
			return (1);
		}
		*flag = 3;
	}
	return (0);
}

int	check_meta_word(char *str, int *flag, int *count, int *i)
{
	if (str[*i] == ' ' || str[*i] == '$')
		*flag = 1;
	else if (str[*i + 1] != '\0' && (!ft_memcmp(&str[*i], ">>", 2) || \
	!ft_memcmp(&str[*i], "<<", 2)))
	{
		*flag = 1;
		*count += 1;
		*i += 1;
	}
	else if (str[*i] == '|' || str[*i] == '>' || str[*i] == '<')
	{
		*flag = 1;
		*count += 1;
	}
	else
		return (0);
	return (1);
}

int	count_word(char *str, int i, int count, int flag)
{
	while (str[++i] != '\0')
	{
		if (str[i + 1] != '\0' && str[i + 2] != '\0' && \
		(!(ft_memcmp(&str[i], ">>>", 3)) || !ft_memcmp(&str[i], "<<<", 3)))
		{
			ft_putstr_fd("redirection input error\n", STDERR);
			return (0);
		}
		if (check_quote(&flag, str, &i, &count))
			continue ;
		if (flag == 2 || flag == 3)
			continue ;
		if (check_meta_word(str, &flag, &count, &i))
			;
		else
		{
			if (flag == 1)
				count++;
			flag = 0;
		}
	}
	if (i != 0 && count == 0)
		count = 1;
	return (count);
}
