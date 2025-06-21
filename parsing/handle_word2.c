/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_word2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 22:22:50 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 22:22:50 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	handle_space_token(t_cmd *last_cmd, t_separation **current_token)
{
	split_variable_command(last_cmd, (*current_token)->str);
	*current_token = (*current_token)->next;
}

void	handle_regular_token(t_cmd *last_cmd, t_separation **current_token)
{
	last_cmd->command = ft_strdup((*current_token)->str);
	last_cmd->args = malloc(sizeof(char *) * 2);
	if (!last_cmd->args)
		return ;
	last_cmd->args[0] = ft_strdup(last_cmd->command);
	last_cmd->args[1] = NULL;
	*current_token = (*current_token)->next;
}

void	parse_word_token(t_cmd **cmd_list_head, t_separation **token_lst)
{
	t_separation	*current_token;
	t_cmd			*last_cmd;

	current_token = *token_lst;
	last_cmd = get_last_command(*cmd_list_head);
	if (last_cmd->command == NULL
		&& (current_token->type == WORD || current_token->type == VAR))
	{
		if (current_token->var_expand && has_space(current_token->str)
			&& !current_token->expand_quoted)
		{
			handle_space_token(last_cmd, &current_token);
		}
		else
		{
			handle_regular_token(last_cmd, &current_token);
		}
	}
	if (current_token)
		process_command_args(&current_token, last_cmd);
	*token_lst = current_token;
}
