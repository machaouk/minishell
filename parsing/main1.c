/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 22:07:47 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 22:07:47 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	g_last_exit_code = 0;

void	minishell_interactive(t_data *data)
{
	while (1)
	{
		set_signals();
		data->user_input = readline("minishell~$ ");
		if (!data->user_input)
		{
			write(2, "exit\n", 5);
			break ;
		}
		if (process_user_input(data) == true)
		{
			if (data->cmd)
				g_last_exit_code = execution(data);
		}
		cleanup_shell_data(data, false);
	}
}

int	main(int ac, char **av, char **env)
{
	t_data	data;

	ft_initialise_data(&data, env);
	if (!validate_startup_args(&data, ac, av))
		exit_shell(&data, EXIT_FAILURE);
	if (data.interactive)
		minishell_interactive(&data);
	cleanup_shell_data(&data, true);
	exit (g_last_exit_code);
}
