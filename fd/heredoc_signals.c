/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlameira <mlameira@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 12:09:10 by mlameira          #+#    #+#             */
/*   Updated: 2025/05/01 14:05:41 by mlameira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	heredoc_sighandler(int sig)
{
	(void)sig;
	printf("%s\n", __func__);
	ft_close(glob()->pipes->doc_pipe[1]);
	ft_default_signals();
	ft_exit(130);
}

void	heredoc_signals(void)
{
	struct sigaction	sa;

	sa.sa_handler = heredoc_sighandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sa, NULL);
	sigemptyset(&sa.sa_mask);
}
