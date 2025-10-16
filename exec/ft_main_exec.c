/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlameira <mlameira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 13:22:26 by nsilva-n          #+#    #+#             */
/*   Updated: 2025/05/01 14:30:38 by mlameira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	ft_isbadcommand(t_pipex *pipes)
{
	t_pipex	*temp;

	temp = pipes;
	while (temp)
	{
		if (temp->bad_command)
			return (true);
		temp = temp->next;
	}
	return (false);
}

bool	ft_main_exec(t_pipex *pipes)
{
	if (pipes && (ft_rep_in_redir(pipes) || ft_rep_out_redir(pipes)))
		;
	if (ft_isbadcommand(pipes))
		return (glob()->exit_status = 1, false);
	if (!pipes->next)
		ft_exec_single_cmd(pipes);
	else
	{
		while (pipes)
		{
			if (!ft_new_child(pipes))
				return (false);
			pipes = pipes->next;
		}
		pipes = glob()->pipes;
		while (pipes)
		{
			ft_waitpid(pipes->pid);
			pipes = pipes->next;
		}
	}
	return (close_fds(), ft_main_signals(), true);
}
