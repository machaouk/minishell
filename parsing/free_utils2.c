/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 23:59:01 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 23:59:16 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	cleanup_shell_data(t_data *data, bool clear_history)
{
	data->is_ctrlc = 0;
	data->user_input = NULL;
	if (!data)
		return ;
	free_str_null(&data->user_input);
	if (data->env_arr)
	{
		free_string_array(data->env_arr);
		data->env_arr = NULL;
	}
	clear_token_list(&data->token, &free_str);
	if (data->str)
		free_str_null(&data->str);
	free_command_list(&data->cmd);
	if (clear_history)
	{
		if (data->pwd)
			free_str_null(&data->pwd);
		if (data->env)
			free_env_list(&data->env);
		if (data->export)
			free_env_list(&data->export);
		rl_clear_history();
		exit (g_last_exit_code);
	}
}
