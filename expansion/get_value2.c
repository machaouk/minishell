/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_value2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 22:31:29 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 22:31:37 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_value(t_separation *token, char *str, t_env *env_list)
{
	char	*value;
	char	*var;

	value = NULL;
	var = extract_variable(str);
	if (var && does_var_exist(env_list, var) == 0)
		value = get_existing_env_value(token, env_list, var);
	else if (var && ft_strcmp(var, "?") == 0)
		value = ft_itoa(g_last_exit_code);
	else
		value = ft_strdup("");
	free_str(var);
	return (value);
}

char	*get_value_heredoc(t_separation *token, char *str, t_env *env_list)
{
	char	*value;
	char	*var;

	var = NULL;
	value = NULL;
	var = extract_variable(str);
	if (var && does_var_exist(env_list, var) == 0)
		value = ft_strdup(find_env_var(env_list, var));
	else if (var && ft_strcmp(var, "?") == 0)
		value = ft_itoa(g_last_exit_code);
	else
		value = ft_strdup("");
	free_str(var);
	return (value);
}
