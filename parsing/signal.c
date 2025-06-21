/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 22:06:12 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 22:06:12 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	set_signals(void)
{
	signal(SIGINT, reset_input_prompt);
	signal(SIGQUIT, SIG_IGN);
}

void	reset_input_prompt(int signo)
{
	g_last_exit_code = 130;
	(void)signo;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	set_child_sig(void)
{
	signal(SIGINT, handle_fork_sig);
	signal(SIGQUIT, handle_fork_sig);
}

void	handle_sigint_heredoc(int sig)
{
	if (sig == SIGINT)
	{
		write(1, "\n", 1);
		g_last_exit_code = 130;
		exit(130);
	}
}
