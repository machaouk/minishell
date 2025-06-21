/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args1_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 22:53:40 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 22:54:52 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	append_default_args(t_separation **token_node, t_cmd *cmd)
{
	int				arg_count;
	int				existing_len;
	char			**new_args;
	t_separation	*current;

	arg_count = 0;
	existing_len = 0;
	current = *token_node;
	while ((current->type == WORD || current->type == VAR))
	{
		arg_count++;
		current = current->next;
	}
	while (cmd->args[existing_len])
		existing_len++;
	new_args = malloc(sizeof(char *) * (arg_count + existing_len + 2));
	if (!new_args)
		return (FAILURE);
	new_args = extend_args_with_tokens(existing_len, new_args, cmd, token_node);
	if (!new_args)
		return (FAILURE);
	free_string_array(cmd->args);
	cmd->args = new_args;
	*token_node = current;
	return (SUCCESS);
}

int	process_command_args(t_separation **token_node, t_cmd *last_cmd)
{
	if (ft_strcmp(last_cmd->command, "echo") == 0)
	{
		if (last_cmd->args == NULL)
			return (initialize_echo_arguments(token_node, last_cmd));
		else
			return (append_echo_arguments(token_node, last_cmd));
	}
	else
	{
		if (last_cmd != NULL && last_cmd->args == NULL)
			return (initialize_default_args(token_node, last_cmd));
		else
			return (append_default_args(token_node, last_cmd));
	}
	return (SUCCESS);
}
