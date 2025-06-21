/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_errors2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 21:01:59 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 21:01:59 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_error_invalid_next_word_after_pipe(t_separation *temp)
{
	const char	*next_word;

	if (temp->type == PIPE && temp->next && temp->next->type == WORD)
	{
		next_word = temp->next->str;
		if (next_word[0] == ')' || next_word[0] == '!' || next_word[0] == '&')
		{
			display_error_message("syntax error near unexpected token",
				next_word, true);
			return (FAILURE);
		}
	}
	return (SUCCESS);
}

int	check_error_invalid_chars_in_word(t_separation *temp)
{
	int			i;
	char		c;

	if (temp->type == WORD && temp->str)
	{
		i = 0;
		while (temp->str[i])
		{
			c = temp->str[i];
			if (c == '(' || c == ')' || c == '!'
				|| c == ';' || c == '{' || c == '}')
			{
				display_error_message(
					"syntax error near unexpected token",
					temp->str, true);
				return (FAILURE);
			}
			i++;
		}
	}
	return (SUCCESS);
}

static void	print_syntax(int hint)
{
	if (hint == 0)
	{
		display_error_message(
			"syntax error near unexpected token",
			"newline", true);
	}
	if (hint == 1)
	{
		display_error_message(
			"syntax error near unexpected token",
			"&", true);
	}
	if (hint == 2)
	{
		display_error_message(
			"syntax error near unexpected token",
			"&", true);
	}
}

int	check_error_ampersand(t_separation *temp)
{
	t_separation		*curr;
	int					count;

	if (temp->type == AMPER)
	{
		curr = temp;
		count = 0;
		while (curr && curr->type == AMPER)
		{
			count++;
			curr = curr->next;
		}
		if (count == 1)
		{
			if (temp->next == NULL || temp->next->type == END)
				print_syntax(0);
			else
				print_syntax(1);
			return (FAILURE);
		}
		if (count >= 2)
			return (print_syntax(2), FAILURE);
	}
	return (SUCCESS);
}

int	check_errors_part_one(t_separation *temp)
{
	if (check_error_pipe_after_input(temp) == FAILURE)
		return (FAILURE);
	if (check_error_end_after_redir_or_pipe(temp) == FAILURE)
		return (FAILURE);
	if (check_error_invalid_next_word_after_pipe(temp) == FAILURE)
		return (FAILURE);
	if (check_error_invalid_chars_in_word(temp) == FAILURE)
		return (FAILURE);
	if (check_error_ampersand(temp) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}
