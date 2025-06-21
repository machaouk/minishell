/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util3_lexification.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 21:43:29 by machaouk          #+#    #+#             */
/*   Updated: 2025/06/03 10:34:17 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	handle_special_separator(t_data *data)
{
	int			*i;
	char		*str;
	int			start;
	int			type;

	i = data->index_ptr;
	str = data->str;
	start = data->start;
	type = data->sep_type;
	if (*i != 0 && is_separator(str, *i - 1) == 0)
		malloc_word(data);
	malloc_separator(&data->token, str, *i, type);
	malloc_separator(&data->token, str, *i + 2, PIPE);
	*i += 2;
}

static void	handle_general_separator(t_data *data)
{
	int		*i;
	char	*str;
	int		start;
	int		type;

	i = data->index_ptr;
	str = data->str;
	start = data->start;
	type = data->sep_type;
	if (*i != 0 && is_separator(str, *i - 1) == 0)
		malloc_word(data);
	if (type == APPEND || type == HEREDOC || type == PIPE
		|| type == INPUT || type == TRUNC || type == END || type == AMPER)
	{
		malloc_separator(&data->token, str, *i, type);
		if (type == APPEND || type == HEREDOC)
			(*i)++;
	}
}

int	malloc_word_separator(t_data *data)
{
	int		type;
	int		*i;
	int		start;
	char	*str;

	i = data->index_ptr;
	start = data->start;
	str = data->str;
	type = is_separator(str, *i);
	if (type)
	{
		data->sep_type = type;
		if ((type == HEREDOC || type == APPEND) && str[*i + 2] == '|')
		{
			handle_special_separator(data);
			data->start = *i + 1;
		}
		else
		{
			handle_general_separator(data);
			data->start = *i + 1;
		}
	}
	return (data->start);
}

int	handle_unclosed_quotes(int status)
{
	if (status == DQUOTE)
		display_error_message("unclosed DQUOTES", "\"", true);
	else if (status == SQUOTE)
		display_error_message("unclosed SQUOTES", "\'", true);
	g_last_exit_code = 2;
	return (1);
}

int	tokenization(t_data *data, char *str)
{
	int	i;
	int	end;

	i = -1;
	end = ft_strlen(str);
	data->token = NULL;
	data->str = str;
	data->start = 0;
	data->status = DFLT;
	data->index_ptr = &i;
	while (++i <= end)
	{
		data->status = find_status(data->status, str, i);
		if (data->status == DFLT)
			data->start = malloc_word_separator(data);
	}
	if (data->status != DFLT)
		return (handle_unclosed_quotes(data->status));
	if (!data->token)
		return (1);
	return (0);
}
