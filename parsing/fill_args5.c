/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 23:05:06 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 23:31:43 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	copy_existing_args(int existing_len, char **new_args, t_cmd *last_cmd)
{
	int	i;

	i = 0;
	while (i < existing_len)
	{
		new_args[i] = ft_strdup(last_cmd->args[i]);
		if (!new_args[i])
			return (0);
		i++;
	}
	return (i);
}

int	handle_joined_token(int *i, char **new_args, t_separation **current_token)
{
	new_args[*i] = combine_vars(current_token);
	if (!new_args[*i])
		return (0);
	(*i)++;
	*current_token = (*current_token)->next;
	return (1);
}

int	handle_split_var(int *i, char **new_args, t_separation **current_token)
{
	char	**split;
	int		j;

	split = ft_split((*current_token)->str, ' ');
	if (!split)
		return (0);
	j = 0;
	while (split[j])
	{
		new_args[(*i)++] = ft_strdup(split[j]);
		if (!new_args[(*i) - 1])
		{
			free_string_array(split);
			return (0);
		}
		j++;
	}
	free_string_array(split);
	*current_token = (*current_token)->next;
	return (1);
}

int	process_tokens(int *i, char **new_args, t_separation **current_token)
{
	if ((*current_token)->join == true && (*current_token)->expand_quoted)
	{
		if (!handle_joined_token(i, new_args, current_token))
			return (0);
	}
	else if ((*current_token)->type == VAR
		&& has_space((*current_token)->str) && !(*current_token)->expand_quoted)
	{
		if (!handle_split_var(i, new_args, current_token))
			return (0);
	}
	else
	{
		new_args[(*i)++] = ft_strdup((*current_token)->str);
		if (!new_args[(*i) - 1])
			return (0);
		*current_token = (*current_token)->next;
	}
	return (1);
}

char	**copy_args_to_new_tab(int existing_len, char **new_args,
	t_cmd *last_cmd, t_separation *current_token)
{
	int	i;

	i = copy_existing_args(existing_len, new_args, last_cmd);
	if (i < existing_len)
		return (NULL);
	while (current_token && (current_token->type == WORD
			|| current_token->type == VAR))
	{
		if (!process_tokens(&i, new_args, &current_token))
			return (NULL);
	}
	new_args[i] = NULL;
	return (new_args);
}
