/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expande_var2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 21:58:08 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 21:58:30 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	expand_variables(t_data *data, t_separation **tokens)
{
	t_separation	*curr;

	curr = *tokens;
	while (curr)
	{
		if (curr->type == VAR)
			process_variable_token(data, &curr);
		curr = curr->next;
	}
	remove_empty_variables(tokens);
	return (0);
}

char	*expand_heredoc_variables(t_data *data, char *str)
{
	int		i;
	char	*tmp_str;
	int		len_str;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && !is_var_separator(str[i + 1])
			&& !is_var_quoted(str, i))
		{
			if (i == 0 || str[i - 1] != '\\')
			{
				if ((count_preceding_dollars(str, i)) % 2 == 0)
				{
					str = replace_heredoc_var(str,
							get_value_heredoc(NULL, str + i,
								data->env), i);
					i = -1;
				}
			}
		}
		i++;
	}
	return (str);
}
