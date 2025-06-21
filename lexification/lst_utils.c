/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 20:47:05 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 20:47:05 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	delete_token(t_separation *token, void (*del)(void *))
{
	if (!token || !del)
		return ;
	if (token->str)
	{
		(*del)(token->str);
		token->str = NULL;
	}
	if (token->str_copy)
	{
		(*del)(token->str_copy);
		token->str_copy = NULL;
	}
	if (token->save_value)
		free_str_null(&token->save_value);
	if (token->prev)
		token->prev->next = token->next;
	if (token->next)
		token->next->prev = token->prev;
	free_str(token);
}

void	clear_token_list(t_separation **list, void (*del)(void *))
{
	t_separation	*current;
	t_separation	*next;

	if (!list || !*list)
		return ;
	current = *list;
	while (current)
	{
		next = current->next;
		delete_token(current, del);
		current = next;
	}
	*list = NULL;
}
