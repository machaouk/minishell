/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_startup_argss.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 22:05:53 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 22:05:53 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	validate_startup_args(t_data *data, int ac, char **av)
{
	if (ac != 1)
		return (usage_message(false));
	else
		data->interactive = true;
	return (true);
}
