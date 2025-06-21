/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_errors.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 20:54:05 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 20:54:05 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	case_prev_input_and_pipe(t_separation *prev, t_separation *token_node)
{
	if ((prev->type >= INPUT && prev->type <= APPEND)
		&& token_node->type == PIPE)
		return (true);
	if ((prev->type == HEREDOC || prev->type == APPEND)
		&& token_node->type == PIPE)
		return (true);
	if (token_node->type == PIPE && prev->type == PIPE)
		return (true);
	return (false);
}

bool	case_consecutive_inputs(t_separation *prev, t_separation *token_node)
{
	if ((token_node->type >= INPUT && token_node->type <= APPEND)
		&& (prev->type >= INPUT && prev->type <= APPEND))
	{
		if (!token_node->prev->next || token_node->prev->next->type != WORD)
			return (true);
		if (!token_node->next || token_node->next->type != WORD)
			return (true);
		return (false);
	}
	return (false);
}

bool	case_pipe_and_input(t_separation *prev, t_separation *token_node)
{
	if ((token_node->type >= INPUT && token_node->type <= APPEND
			&& prev->type == PIPE)
		|| (token_node->type == PIPE
			&& prev->type >= INPUT && prev->type <= APPEND))
	{
		if (!token_node->next || token_node->next->type == PIPE
			|| token_node->next->type == END)
			return (true);
		if (!prev->prev || prev->prev->type == PIPE
			|| prev->prev->type >= INPUT)
			return (true);
		return (false);
	}
	return (false);
}

bool	has_consecutive_ops(t_separation *token_node)
{
	t_separation	*prev;

	if (!token_node || !token_node->prev)
		return (false);
	prev = token_node->prev;
	if (case_prev_input_and_pipe(prev, token_node))
		return (true);
	if (case_consecutive_inputs(prev, token_node))
		return (true);
	if (case_pipe_and_input(prev, token_node))
		return (true);
	return (false);
}

int	check_error_pipe_after_input(t_separation *temp)
{
	if (temp->type == PIPE && temp->prev && temp->prev->type == INPUT)
	{
		if (temp->next == NULL || temp->next->type == END)
		{
			display_error_message(
				"syntax error near unexpected token",
				"|", true);
			return (FAILURE);
		}
	}
	return (SUCCESS);
}
