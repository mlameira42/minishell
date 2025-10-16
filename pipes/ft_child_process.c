/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_child_process.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlameira <mlameira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:39:36 by nsilva-n          #+#    #+#             */
/*   Updated: 2025/05/01 12:53:16 by mlameira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	ft_child_process2(char *path, t_pipex *pipes, char **envp)
{
	if (execve(path, pipes->cmd, envp) == -1)
		return (ft_error_execve(pipes->cmd[0]), \
		ft_free_strs(envp), ft_exit(127));
}

void	ft_child_process(t_pipex *pipes)
{
	char	*path;
	char	**envp;

	if (!pipes || pipes->bad_command)
		ft_close_cmd_fds(pipes);
	ft_input_redir(pipes);
	ft_output_redir(pipes);
	if (pipes->next || pipes->previous)
		ft_close_fds(pipes->pipe);
	if (!pipes->cmd)
		return (ft_close(pipes->out_fd), ft_exit(EXIT_SUCCESS));
	if (ft_isbuiltin(pipes))
		ft_exec_builtin(pipes);
	else
	{
		if (!ft_strcmp(pipes->cmd[0], "cat") && pipes->has_doc)
			ft_exit(0);
		envp = ft_env_to_strs(glob()->env);
		if (!ft_strchr(pipes->cmd[0], '/') && !ft_strchr(pipes->cmd[0], ' '))
			path = ft_get_path(pipes->cmd[0], envp);
		else
			path = pipes->cmd[0];
		ft_child_process2(path, pipes, envp);
	}
}
