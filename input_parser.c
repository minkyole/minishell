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

char	*cut_character_single_quote(int *i, char *inp)
{
    int     j;
    char    *tmp;
    int     k;

    j = *i + 1;
    k = 1;
    while (inp[j] && inp[j] != '\'')
        j++;
    tmp = (char *) malloc (sizeof (char) * j - *i + 1);
	if (!tmp)
		exit (1);
	tmp[0] = inp[*i];
    j = *i + 1;
	while (1)
	{
		tmp[k] = inp[j];
		if (inp[j] && inp[j] == '\'')
		{
			k++;
			j++;
			break;
		}
		if (inp[j] == '\0')
		{
			ft_putstr_fd("not close quote\n", 2);
			return (NULL);
		}
        k++;
        j++;
    }
	tmp[k] = '\0';
	*i = j;
	return (tmp);
}


char *cut_charactor_double_quote(int *i, char *inp)
{
    int     j;
    char    *tmp;
    int     k;

    j = *i + 1;
	k = 1;
    while (inp[j] && inp[j] != '\"')
        j++;
    tmp = (char *) malloc (sizeof (char) * j - *i + 1);
	if (!tmp)
		exit (1);
	tmp[0] = inp[*i];
    j = *i + 1;
    while (1)
    {
        tmp[k] = inp[j];
		if (inp[j] && inp[j] == '\"')
		{
			k++;
			j++;
			break;
		}
		if (inp[j] == '\0')
		{
			ft_putstr_fd("not close quote\n", 2);
			return (NULL);
		}
        k++;
		j++;
    }
	tmp[k] = '\0';
	*i = j;
	return (tmp);
}

char *cut_charactor_space(char *inp, int start, int end)
{
	char *temp;
	int i;

	i = -1;
	temp = malloc(end - start + 1);
	if (!temp)
		exit (1);
	while (start <=end)
	{
		temp[++i] = inp[start];
		start++;
	}
	temp[i] = '\0';
	return (temp);
}

char **cut_character_array(char *inp, int **token_combine)
{
    int i = 0;
    int return_idx = 0;
    int len;
    char **return_value;
	int	flag = 1;
	int	start;
	int	cnt_word;
	int	combine_cnt;

	start = 0;
	combine_cnt = 0;
	len = ft_strlen(inp);
	cnt_word = count_word(inp, -1, 0, 1);
	if (cnt_word == 0)
		return (NULL);
    return_value = malloc((cnt_word + 1) * sizeof (char *));
	*token_combine = malloc ((cnt_word + 1) * sizeof (int));
	while (inp[i] == ' ')
		i++;
    while (i < len)
    {
		if ((flag == 1 && inp[i] == ' ') || (flag == 2 && (inp[i] == ' ' || inp[i] == '\'' || \
		inp[i] == '\"' || inp[i] == '<' || inp[i] == '>' || inp[i] == '|')))
		{
			(*token_combine)[return_idx] = combine_cnt;
			return_value[return_idx++] = cut_charactor_space(inp, start, i);
			flag = 0;
			while (inp[i] == ' ')
			{
				i++;
				++combine_cnt;
			}
		}
		if (i >= len)
			break ;
		else if(inp[i + 1] != '\0' && (!ft_memcmp(&inp[i], "<<", 2) || !ft_memcmp(&inp[i], ">>", 2)))
		{
			if (flag == 2)
			{
				(*token_combine)[return_idx] = combine_cnt;
				return_value[return_idx++] = cut_charactor_space(inp, start, i);
			}
			flag = 0;
			++combine_cnt;
			(*token_combine)[return_idx] = combine_cnt;
			if (!ft_memcmp(&inp[i], "<<", 2))
				return_value[return_idx++] = ft_strdup("<<");
			if (!ft_memcmp(&inp[i], ">>", 2))
				return_value[return_idx++] = ft_strdup(">>");
			i += 2;
			while (inp[i] == ' ')
				i++;
			++combine_cnt;
			flag = 1;
			start = i;
			continue ;
		}
		else if (flag == 2 && inp[i] == '$')
		{
			(*token_combine)[return_idx] = combine_cnt;
			return_value[return_idx++] = cut_charactor_space(inp, start, i);
			start = i;
			flag = 2;
		}
		else if (inp[i] == '>')
		{
			++combine_cnt;
			(*token_combine)[return_idx] = combine_cnt;
			return_value[return_idx++] = ft_strdup(">");
			i++;
			while (inp[i] == ' ')
				i++;
			++combine_cnt;
			start = i;
			continue ;
		}
		else if (inp[i] == '<')
		{
			++combine_cnt;
			(*token_combine)[return_idx] = combine_cnt;
			return_value[return_idx++] = ft_strdup("<");
			i++;
			while (inp[i] == ' ')
				i++;
			++combine_cnt;
			start = i;
			continue ;
		}
		else if (inp[i] == '|')
		{
			++combine_cnt;
			(*token_combine)[return_idx] = combine_cnt;
			return_value[return_idx++] = ft_strdup("|");
			i++;
			while (inp[i] == ' ')
				i++;
			++combine_cnt;
			start = i;
			continue ;
		}
        else if (inp[i] == '\'')
		{
			(*token_combine)[return_idx] = combine_cnt;
            return_value[return_idx++] = cut_character_single_quote(&i, inp);
			if (return_value[return_idx - 1] == NULL)
			{
				free_two_dimension_array(return_value, cnt_word + 1);
				return (NULL);
			}
			while (inp[i] == ' ')
			{
				i++;
				++combine_cnt;
			}
			flag = 1;
			start = i--;
		}
		else if (inp[i] == '\"')
		{
			(*token_combine)[return_idx] = combine_cnt;
        	return_value[return_idx++] = cut_charactor_double_quote(&i, inp);
			if (return_value[return_idx - 1] == NULL)
			{
				free_two_dimension_array(return_value, cnt_word + 1);
				return (NULL);
			}
			flag = 1;
			while (inp[i] == ' ')
			{
				i++;
				++combine_cnt;
			}
			start = i--;
		}
		else if (flag == 0 && inp[i] == ' ')
			++combine_cnt;
		else
		{
			if (flag == 1)
				flag = 2;
			if (flag == 0)
			{
				flag = 2;
				start = i;
			}
		}
		i++;
    }
	if (flag == 2 && start != i)
	{
		(*token_combine)[return_idx] = combine_cnt;
		return_value[return_idx++] = cut_charactor_space(inp, start, i);
	}
	return_value[return_idx] = 0;
	return (return_value);
}
