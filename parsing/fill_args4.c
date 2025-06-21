/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 23:02:54 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 23:29:34 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	remove_empty_variables(t_separation **tokens)
{
	t_separation	*current;
	t_separation	*next;

	current = *tokens;
	while (current)
	{
		next = current->next;
		if (current->type == VAR && current->str[0] == '\0'
			&& current->is_var == false)
		{
			if (current == *tokens)
				*tokens = next;
			delete_token(current, free_str);
		}
		current = next;
	}
}

int	init_echo_command(t_cmd *last_cmd, int *i)
{
	if (last_cmd && last_cmd->command)
		last_cmd->args[*i] = ft_strdup(last_cmd->command);
	else
		last_cmd->args[*i] = NULL;
	if (!last_cmd->args[*i])
		return (FAILURE);
	(*i)++;
	return (SUCCESS);
}

int	handle_quoted_token(t_separation **token, t_cmd *cmd, int *i)
{
	if (token && *token && (*token)->str)
		cmd->args[*i] = ft_strdup((*token)->str);
	else
		cmd->args[*i] = NULL;
	if (!cmd->args[*i])
		return (FAILURE);
	(*i)++;
	*token = (*token)->next;
	return (SUCCESS);
}

int	handle_split_var1(t_separation **token, t_cmd *cmd, int *i)
{
	char	**split;
	int		j;

	split = ft_split((*token)->str, ' ');
	if (!split)
		return (FAILURE);
	j = 0;
	while (split[j])
	{
		cmd->args[*i] = ft_strdup(split[j]);
		if (!cmd->args[*i])
		{
			free_string_array(split);
			return (FAILURE);
		}
		(*i)++;
		j++;
	}
	free_string_array(split);
	*token = (*token)->next;
	return (SUCCESS);
}

int	process_echo_tokens(t_separation **token, t_cmd *cmd, int *i)
{
	if ((*token)->join)
	{
		cmd->args[*i] = combine_vars(token);
		if (!cmd->args[*i])
			return (FAILURE);
		(*i)++;
		return (SUCCESS);
	}
	if ((*token)->quoted && (*token)->expand_quoted)
		return (handle_quoted_token(token, cmd, i));
	if ((*token)->type == VAR && has_space((*token)->str))
		return (handle_split_var1(token, cmd, i));
	cmd->args[*i] = ft_strdup((*token)->str);
	if (!cmd->args[*i])
		return (FAILURE);
	(*i)++;
	*token = (*token)->next;
	return (SUCCESS);
}
