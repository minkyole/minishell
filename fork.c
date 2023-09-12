/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/22 22:46:40 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/05 18:27:03 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_node	*check_cur_command_builtin(t_linked_list **cmd_list, t_pipex *pipex)
{
	t_node	*temp;
	int		i;

	i = 0;
	temp = (*cmd_list)->head;
	while (1)
	{
		if (temp->type == COMMAND || temp->type == BUILTIN)
		{
			++i;
			if (pipex->num + 1 <= i)
				break ;
		}
		if (temp->next == (*cmd_list)->head)
			return (NULL);
		temp = temp->next;
	}
	if (temp->type == BUILTIN)
		pipex->if_builtin = return_builtin_num(temp);
	return (temp);
}

void	make_cur_cmd_list_arr(t_linked_list **cmd_list, t_node *temp, \
t_linked_list *builtin_list, char ***return_arr)
{
	t_node	*temp2;
	t_node	*temp3;
	int		i;
	int		j;

	temp2 = temp;
	i = 0;
	j = -1;
	while (temp2 != (*cmd_list)->head && temp2->type != 6)
	{
		temp3 = make_new_node(temp2 -> item);
		temp3 -> type = temp2 -> type;
		add_last(builtin_list, temp3);
		temp2 = temp2->next;
		i++;
	}
	*return_arr = malloc((i + 1) * sizeof(char *));
	while (++j < i)
	{
		(*return_arr)[j] = ft_strdup((temp)->item);
		temp = (temp)->next;
	}
	(*return_arr)[j] = NULL;
}

char	**cmd_list_change_array(t_linked_list **cmd_list, t_pipex *pipex)
{
	t_node			*temp;
	t_linked_list	*builtin_list;
	char			**return_arr;
	int				j;

	builtin_list = make_new_list();
	j = -1;
	temp = check_cur_command_builtin(cmd_list, pipex);
	make_cur_cmd_list_arr(cmd_list, temp, builtin_list, &return_arr);
	delete_all(*cmd_list);
	*cmd_list = builtin_list;
	return (return_arr);
}

void	fork_process(t_pipex *pipex, char **env, t_linked_list *list[3])
{
	int	path_idx;

	pipex->cmd = cmd_list_change_array((&list[CMD_LIST]), pipex);
	if (pipex->cmd == NULL)
		error(0, NULL);
	pipex->env = env;
	path_idx = check_path(pipex);
	if (path_idx == -1)
	{
		printf("mongshell: %s: No such file or directory\n", pipex -> cmd[0]);
		exit_status = 127;
		exit(127);
	}
	pipex->env = ft_split(&env[path_idx][5], ':');
	if (pipex->env == NULL || path_idx == -1 || \
	(!ft_strncmp(find_environ(list[ENV_LIST], "PATH"), "\0", 2)))
		error(0, NULL);
	if (pipex->pipe_num == 0)
		execve_start_only_one(pipex, env, list[CMD_LIST]);
	else if (pipex->num == 0)
		execve_start_first(pipex, env, list);
	else if (pipex->num == pipex->pipe_num)
		execve_start_last(pipex, env, list);
	else
		execve_start_cmd(pipex, env, list);
}
