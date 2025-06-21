/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util4_lexification.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 21:35:14 by machaouk          #+#    #+#             */
/*   Updated: 2025/06/03 10:21:23 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	expand_quotes(char *str, t_separation *token)
{
	int	status;
	int	i;

	status = 0;
	i = 0;
	while (str[i])
	{
		if ((str[i] == '\'' || str[i] == '\"') && status == DFLT)
		{
			if (str[i] == '\'')
				status = SQUOTE;
			else
				status = DQUOTE;
			if (loop(str + i + 1, str[i]) == 0)
				token->expand_quoted = true;
		}
		else if ((str[i] == '\'' && status == SQUOTE) || (str[i] == '\"'
				&& status == DQUOTE))
		{
			status = DFLT;
		}
		i++;
	}
	return (0);
}

static void	check_quoted(t_separation *token, char *word)
{
	expand_quotes(word, token);
	if (loop_var_expand(word) == 0)
		token->var_expand = true;
	if (contains_quotes(word))
		token->quoted = true;
}

int	malloc_word(t_data *data)
{
	char			*word;
	t_separation	*new_token;
	int				start;
	int				index;
	char			*str;

	start = data->start;
	index = *(data->index_ptr);
	str = data->str;
	word = extract_word(str, start, index);
	if (!word)
		return (1);
	new_token = ft_new_token(word, ft_strdup(word), WORD, DFLT);
	if (!new_token)
	{
		free(word);
		return (1);
	}
	check_quoted(new_token, word);
	add_token(&data->token, new_token);
	return (0);
}

int	is_separator(char *str, int i)
{
	if ((str[i] > 8 && str[i] < 14) || str[i] == 32)
		return (SPACES);
	else if (str[i] == '|')
		return (PIPE);
	else if (str[i] == '<' && str[i + 1] == '<')
		return (HEREDOC);
	else if (str[i] == '>' && str[i + 1] == '>')
		return (APPEND);
	else if (str[i] == '<')
		return (INPUT);
	else if (str[i] == '>')
		return (TRUNC);
	else if (str[i] == '\0')
		return (END);
	else if (str[i] == '&')
		return (AMPER);
	return (0);
}

int	find_status(int status, char *str, int i)
{
	if (str[i] == '\'' && status == DFLT)
		status = SQUOTE;
	else if (str[i] == '\"' && status == DFLT)
		status = DQUOTE;
	else if (str[i] == '\'' && status == SQUOTE)
		status = DFLT;
	else if (str[i] == '\"' && status == DQUOTE)
		status = DFLT;
	return (status);
}
