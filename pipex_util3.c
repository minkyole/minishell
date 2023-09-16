/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_util3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/16 16:04:11 by minkyole          #+#    #+#             */
/*   Updated: 2023/09/16 16:04:12 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*check_command_is_invaild(t_pipex *pipex)
{
	if (access(pipex->cmd[0], F_OK) == 0)
		return (pipex->cmd[0]);
	return (NULL);
}
