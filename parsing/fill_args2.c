/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 22:56:46 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 22:56:46 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*combine_vars(t_separation **token_node)
{
	t_separation	*current_token;
	char			*result;
	char			*tmp;

	current_token = *token_node;
	if (current_token && current_token->str)
		result = ft_strdup(current_token->str);
	else
		result = NULL;
	while (current_token->next && current_token->next->type == VAR
		&& current_token->next->join == true)
	{
		tmp = result;
		result = ft_strjoin(result, current_token->next->str);
		free(tmp);
		current_token = current_token->next;
	}
	*token_node = current_token;
	return (result);
}

int	count_split_words(char *str)
{
	char	**split;
	int		i;
	int		count;

	split = ft_split(str, ' ');
	count = 0;
	i = 0;
	if (!split)
		return (1);
	while (split[i])
	{
		count++;
		i++;
	}
	free_string_array(split);
	return (count);
}

int	handle_join_and_quoted(t_separation **token)
{
	if ((*token)->join == true)
	{
		while ((*token)->next && (*token)->next->type == VAR
			&& (*token)->next->join == true)
		{
			(*token) = (*token)->next;
		}
		return (1);
	}
	else if ((*token)->quoted)
		return (1);
	return (0);
}

int	count_arguments(t_separation *current_token)
{
	int	count;

	count = 0;
	while (current_token && (current_token->type == WORD
			|| current_token->type == VAR))
	{
		if (handle_join_and_quoted(&current_token))
			count++;
		else if (current_token->type == VAR
			&& has_space(current_token->str)
			&& !current_token->quoted)
			count += count_split_words(current_token->str);
		else
			count++;
		current_token = current_token->next;
	}
	return (count);
}
