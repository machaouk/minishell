/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 21:54:23 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 22:01:27 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	toggle_quote_status(t_separation **token, char c)
{
	if (c == '\'' && (*token)->status == DFLT)
		(*token)->status = SQUOTE;
	else if (c == '\'' && (*token)->status == SQUOTE)
		(*token)->status = DFLT;
	else if (c == '"' && (*token)->status == DFLT)
		(*token)->status = DQUOTE;
	else if (c == '"' && (*token)->status == DQUOTE)
		(*token)->status = DFLT;
}

bool	is_var_separator(char c)
{
	return (c == '$' || c == ' ' || c == '=' || c == '\0');
}

bool	is_var_quoted(char *str, int i)
{
	if (i > 0)
	{
		if (str[i - 1] == '\"' && str[i + 1] == '\"')
			return (true);
		else
			return (false);
	}
	return (false);
}

int	count_preceding_dollars(char *str, int pos)
{
	int	count;

	count = 0;
	while (pos - 1 >= 0 && str[pos - 1] == '$')
	{
		count++;
		pos--;
	}
	return (count);
}

void	process_variable_token(t_data *data, t_separation **curr)
{
	int	i;
	int	dollar_count;

	i = 0;
	while ((*curr)->str[i])
	{
		toggle_quote_status(curr, (*curr)->str[i]);
		if ((*curr)->str[i] == '$' && !is_var_separator((*curr)->str[i + 1])
			&& !is_var_quoted((*curr)->str, i) && ((*curr)->status == DFLT
				|| (*curr)->status == DQUOTE))
		{
			if (i == 0 || (*curr)->str[i - 1] != '\\')
			{
				dollar_count = count_preceding_dollars((*curr)->str, i);
				if (dollar_count % 2 == 0)
				{
					replace_variable(curr, get_value(*curr, (*curr)->str + i,
							data->env), i);
					continue ;
				}
			}
		}
		i++;
	}
}
