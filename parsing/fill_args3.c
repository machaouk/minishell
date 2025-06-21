/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 23:01:08 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 23:23:57 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	initialize_echo_arguments(t_separation **token_node, t_cmd *last_cmd)
{
	int				nb_args;
	t_separation	*current_token;
	int				i;

	remove_empty_variables(token_node);
	current_token = *token_node;
	nb_args = count_arguments(current_token);
	last_cmd->args = malloc(sizeof(char *) * (nb_args + 2));
	if (!last_cmd->args)
		return (FAILURE);
	i = 0;
	if (!init_echo_command(last_cmd, &i))
		return (FAILURE);
	while (current_token && (current_token->type == WORD
			|| current_token->type == VAR))
	{
		if (!process_echo_tokens(&current_token, last_cmd, &i))
			return (FAILURE);
	}
	last_cmd->args[i] = NULL;
	*token_node = current_token;
	return (SUCCESS);
}

int	calculate_existing_len(t_cmd *last_cmd)
{
	int	len;

	if (!last_cmd->args)
		return (0);
	len = 0;
	while (last_cmd->args[len])
		len++;
	return (len);
}

int	cleanup_old_args(t_cmd *last_cmd, int len)
{
	int	k;

	if (!last_cmd->args)
		return (SUCCESS);
	k = 0;
	while (k < len)
	{
		free(last_cmd->args[k]);
		k++;
	}
	free(last_cmd->args);
	return (SUCCESS);
}

void	advance_token(t_separation **token_node)
{
	t_separation	*current_token;

	current_token = *token_node;
	while (current_token && (current_token->type == WORD
			|| current_token->type == VAR))
		current_token = current_token->next;
	*token_node = current_token;
}

int	append_echo_arguments(t_separation **token_node, t_cmd *last_cmd)
{
	int				nb_args;
	int				len;
	char			**new_tab;
	t_separation	*current_token;

	remove_empty_variables(token_node);
	current_token = *token_node;
	nb_args = count_arguments(current_token);
	len = calculate_existing_len(last_cmd);
	new_tab = malloc(sizeof(char *) * (nb_args + len + 2));
	if (!new_tab)
		return (FAILURE);
	new_tab = copy_args_to_new_tab(len, new_tab, last_cmd, current_token);
	if (!new_tab)
		return (FAILURE);
	cleanup_old_args(last_cmd, len);
	last_cmd->args = new_tab;
	advance_token(token_node);
	return (SUCCESS);
}
