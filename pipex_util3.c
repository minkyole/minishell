/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/16 16:04:11 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/19 16:17:32 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status;

char	*check_command_is_invaild(t_pipex *pipex)
{
	if (access(pipex->cmd[0], F_OK) == 0)
		return (pipex->cmd[0]);
	return (NULL);
}
