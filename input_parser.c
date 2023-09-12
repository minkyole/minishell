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

t_node *dollar_expend(char **inp, t_linked_list *cmd_list, int *is_args, int i)
{
	t_node	*node;
	char	**dollar_split_arr;

	dollar_split_arr = ft_split(inp[i], ' ');
	int j = 0;
	while (dollar_split_arr && dollar_split_arr[j])
	{
		node = make_new_node(dollar_split_arr[j]);
		node -> type = brand_type_append_after(dollar_split_arr[j], *is_args);
		if (dollar_split_arr[j + 1] == NULL)
			return (node);
		add_last(cmd_list, node);
		++j;
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			*is_args = 1;
			cmd_list -> command_num += 1;
		}
	}
	node = make_new_node(ft_strdup(" "));
	return (node);
}

t_node *dollar_expend_append(char **inp, t_linked_list *cmd_list, int *is_args, int i)
{
	t_node	*node;
	char	**dollar_split_arr;

	dollar_split_arr = ft_split(inp[i + 1], ' ');
	int j = 0;
	while (dollar_split_arr && dollar_split_arr[j])
	{
		node = make_new_node(dollar_split_arr[j]);
		if (j == 0)
		{
			node -> item = ft_strjoin(inp[i], dollar_split_arr[j]);
			free (inp[i]);
			inp[i] = node -> item;
		}
		node -> type = brand_type_append_after(dollar_split_arr[j], *is_args);
		if (dollar_split_arr[j + 1] == NULL)
			return (node);
		add_last(cmd_list, node);
		++j;
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			*is_args = 1;
			cmd_list -> command_num += 1;
		}
	}
	node = make_new_node(inp[i]);
	return (node);
}

t_linked_list	*parse_cmd(char **inp, t_linked_list *env_list, int *token_combine)
{
	int				i;
	int				is_args;
	t_linked_list	*cmd_list;
	t_node			*node;

	i = 0;
	is_args = 0;
	cmd_list = make_new_list();
	while (inp[i])
	{
		node = make_new_node(inp[i]);
		node -> type = brand_type(&inp[i], is_args, env_list, cmd_list);
		if (node -> type == REDIRECTING_INPUT || node -> type == REDIRECTING_OUTPUT || \
		node -> type == REDIRECTING_APPEND_OUTPUT || node -> type == HERE_DOC)
			cmd_list -> redirection_num++;
		else if (node -> type == REDIRECTING_FILE)
			cmd_list -> redirection_file_num++;
		node -> item = inp[i];
		if (node -> type == DOLLAR)
		{
			free (node);
			node = dollar_expend(inp, cmd_list, &is_args, i);
			free(inp[i]);
			inp[i] = node -> item;
		}
		while (inp[i + 1] &&token_combine[i] == token_combine[i + 1])
		{
			node -> type = brand_type(&inp[i + 1], is_args, env_list, cmd_list);
			if (node -> type == DOLLAR)
			{
				free (node);
				node = dollar_expend_append(inp, cmd_list, &is_args, i);
				++i;
				continue ;
			}
			node -> item = ft_strjoin(node -> item, inp[i + 1]);
			node -> type = brand_type_append_after(node -> item, is_args);
			i++;
			free (inp[i]);
			inp[i] = node -> item;
		}
		i++;
		add_last(cmd_list, node);
		if (node -> type == COMMAND || node -> type == BUILTIN)
		{
			is_args = 1;
			cmd_list -> command_num += 1;
		}
		else if (node -> type == HERE_DOC)
			cmd_list -> here_doc_num += 1;
		else if (node -> type == PIPE)
			is_args = 0;
	}
	return (cmd_list);
}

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
    int len = ft_strlen(inp);
    char **return_value;
	int	flag = 1;
	int	start;
	int	cnt_word;
	int	combine_cnt;

	start = 0;
	combine_cnt = 0;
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
