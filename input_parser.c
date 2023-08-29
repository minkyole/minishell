/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/28 13:58:05 by minjeon2          #+#    #+#             */
/*   Updated: 2023/08/28 14:02:00 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_linked_list    *parse_cmd(char **inp)
{
    int i;
    int j;
	int is_args;
    t_linked_list   *cmd_list;
    t_node          *node;

    i = 0;
    j = 0;
    is_args = 0;
    cmd_list = make_new_list();
	while (inp[i])
    {
        node = make_new_node(inp[i]);
        node -> type = brand_type(&inp[i], is_args);
		node -> item = inp[i];
        add_last(cmd_list, node);
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			is_args = 1;
			cmd_list -> command_num += 1;
		}
		if (node -> type == PIPE)
			is_args = 0;
        i++;
    }
    return (cmd_list);
}


char *cut_character_single_quote(int *i, char *inp)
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

char **cut_character_array(char *inp)
{
    int i = 0;
    int return_idx = 0;
    int len = ft_strlen(inp);
    char **return_value;
	int	flag = 1;
	int	start;
	int	cnt_word;

	start = 0;
	cnt_word = count_word(inp);
	printf("cnt_word %d\n", cnt_word);
	if (cnt_word == 0)
		return (NULL);
    return_value = malloc((cnt_word + 1) * sizeof (char *));
	while (inp[i] == ' ')
		i++;
    while (i < len)
    {
		if ((i + 1 != '\0' && flag == 2 && (!ft_memcmp(&inp[i], "<<", 2) || \
		!ft_memcmp(&inp[i], ">>", 2))))
		{
			return_value[return_idx++] = cut_charactor_space(inp, start, i);
			flag = 0;
			if (!ft_memcmp(&inp[i], "<<", 2))
				return_value[return_idx++] = ft_strdup("<<");
			if (!ft_memcmp(&inp[i], ">>", 2))
				return_value[return_idx++] = ft_strdup(">>");
			i += 2;
			while (inp[i] == ' ')
				i++;
			flag = 1;
			start = i;
			continue ;
		}
		else if ((flag == 1 && inp[i] == ' ') || (flag == 2 && (inp[i] == ' ' || inp[i] == '\'' || \
		inp[i] == '\"' || inp[i] == '<' || inp[i] == '>' || inp[i] == '|')))
		{
			return_value[return_idx++] = cut_charactor_space(inp, start, i);
			flag = 0;
			while (inp[i] == ' ')
				i++;
		}
		else if (flag == 2 && inp[i] == '$')
		{
			return_value[return_idx++] = cut_charactor_space(inp, start, i);
			start = i;
			flag = 2;
		}
		if (i >= len)
			break ;
		else if (inp[i] == '>')
		{
			return_value[return_idx++] = ft_strdup(">");
			i++;
			while (inp[i] == ' ')
				i++;
			start = i;
			continue ;
		}
		else if (inp[i] == '<')
		{
			return_value[return_idx++] = ft_strdup("<");
			i++;
			while (inp[i] == ' ')
				i++;
			start = i;
			continue ;
		}
		else if (inp[i] == '|')
		{
			return_value[return_idx++] = ft_strdup("|");
			i++;
			while (inp[i] == ' ')
				i++;
			start = i;
			continue ;
		}
        else if (inp[i] == '\'')
		{
            return_value[return_idx++] = cut_character_single_quote(&i, inp);
			if (return_value[return_idx - 1] == NULL)
			{
				free_two_dimension_array(return_value, cnt_word + 1);
				return (NULL);
			}
			while (inp[i] == ' ')
				i++;
			flag = 1;
			start = i--;
		}
		else if (inp[i] == '\"')
		{
        	return_value[return_idx++] = cut_charactor_double_quote(&i, inp);
			if (return_value[return_idx - 1] == NULL)
			{
				free_two_dimension_array(return_value, cnt_word + 1);
				return (NULL);
			}
			flag = 1;
			while (inp[i] == ' ')
				i++;
			start = i--;
		}
		else if (flag == 0 && inp[i] == ' ')
			;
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
		return_value[return_idx++] = cut_charactor_space(inp, start, i);
	return_value[return_idx] = 0;
	return (return_value);
}
