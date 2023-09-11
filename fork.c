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

void find_redirection(t_linked_list *cmd_list, t_pipex *pipex)
{
	t_node *node;

	node = cmd_list -> head -> next;
	while (node != cmd_list -> head)
	{
		if (node -> type == REDIRECTING_INPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			set_redirection(pipex, 1, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		else if (node -> type == REDIRECTING_APPEND_OUTPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			set_redirection(pipex, 3, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		else if(node -> type == REDIRECTING_OUTPUT)
		{
			if (node -> next -> type != REDIRECTING_FILE)
				ft_putstr_fd("mongshell : redirection syntax error\n", 2);
			set_redirection(pipex, 2, node->next->item);
			delete_curr_node(cmd_list, node);
			node = node -> next;
			delete_curr_node(cmd_list, node);
		}
		node = node -> next;
	}
	int i = 0;
	while (pipex->cmd[i])
	{
		free(pipex->cmd[i]);
		i++;
	}
	free(pipex->cmd[i]);
	free(pipex->cmd);

	pipex->cmd = malloc((cmd_list->size + 1) * sizeof(char *));
	i = 0;
	node = cmd_list->head->next;
	while (i < cmd_list->size)
	{
		pipex->cmd[i] = ft_strdup(node->item);
		node = node->next;
		++i;
	}
	pipex->cmd[i] = NULL;
}

char **cmd_list_change_array(t_linked_list **cmd_list, t_pipex *pipex)
{
	int i;
	t_node *temp;
	t_node *temp2;
	t_linked_list *bulitin_list;
	bulitin_list = make_new_list();
	char **return_arr;
	int	j;

	i = 0;
	j = -1;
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
	{
		if (!ft_strncmp(temp -> item, "echo", 5))
			pipex->if_builtin = 1;
		else if (!ft_strncmp(temp -> item, "pwd", 4))
			pipex->if_builtin = 2;
		else if (!ft_strncmp(temp -> item, "exit", 5))
			pipex->if_builtin = 3;
		else if (!ft_strncmp(temp -> item, "export", 7))
			pipex->if_builtin = 4;
		else if (!ft_strncmp(temp -> item, "env", 4))
			pipex->if_builtin = 5;
		else if (!ft_strncmp(temp -> item, "unset", 5))
			pipex->if_builtin = 6;
		else if (!ft_strncmp(temp -> item, "cd", 3))
			pipex->if_builtin = 7;
	}
	temp2 = temp;
	i = 1;
	t_node *tmp_node; 
	while (temp2->next != (*cmd_list) -> head && temp2->next->type != 6)
	{
		tmp_node = make_new_node(temp2 -> item);
		tmp_node -> type = temp2 -> type;
		add_last(bulitin_list, tmp_node);
		temp2 = temp2->next;
		i++;
	}
	tmp_node = make_new_node(temp2 -> item);
	tmp_node -> type = temp2 -> type;
	add_last(bulitin_list, tmp_node);
	return_arr = malloc((i + 1) * sizeof(char *));
	while (++j < i)
	{
		return_arr[j] = ft_strdup(temp->item);
		temp = temp->next;
	}
	return_arr[j] = NULL;
	delete_all(*cmd_list);
	*cmd_list = bulitin_list;
	return (return_arr);
}

void	fork_process(t_pipex *pipex, char **env, t_linked_list *list[3])
{
	int	path_idx;

	pipex->cmd = cmd_list_change_array(&(list[CMD_LIST]), pipex);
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
	if (pipex->env == NULL)
		error(0, NULL);
	if (path_idx == -1)
		error(0, NULL);
	if (!ft_strncmp(find_environ(list[ENV_LIST], "PATH"), "\0", 2))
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
