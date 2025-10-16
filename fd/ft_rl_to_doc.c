/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rl_to_doc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlameira <mlameira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 17:35:47 by nsilva-n          #+#    #+#             */
/*   Updated: 2025/05/01 14:07:50 by mlameira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*ft_final(t_token *token)
{
	t_token	*temp;

	temp = token;
	while (temp->next)
		temp = temp->next;
	while (temp)
	{
		if (temp->type == HERE_DOC)
			return (temp->next->str);
		temp = temp->prev;
	}
	return (NULL);
}

void	ft_rl_to_doc(char *eof, t_pipex *pipes)
{
	char	*help;

	signal(SIGINT, SIG_DFL);
	ft_close(pipes->doc_pipe[0]);
	heredoc_signals();
	while (1)
	{
		help = readline("here_doc>");
		if (!help)
			ft_signal_exit(help, eof, pipes);
		if (!ft_strcmp(help, eof))
		{
			free(help);
			break ;
		}
		glob()->heredoc_str = ft_process_heredoc(help, glob()->heredoc_str);
	}
	if (pipes->cmd && !ft_strcmp(pipes->cmd[0], "cat") && \
		!ft_strcmp(eof, ft_final(glob()->token)))
		ft_fprintf(pipes->doc_pipe[1], "%s", glob()->heredoc_str);
	ft_exit(0);
}
