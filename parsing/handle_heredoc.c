/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 00:08:08 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/03 00:08:08 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*build_string_from_array(char **array)
{
	char	*result;
	char	*temp;
	int		i;

	i = -1;
	result = NULL;
	while (array[++i])
	{
		temp = result;
		if (i == 0)
			result = ft_strdup(array[0]);
		else
		{
			result = ft_strjoin(temp, array[i]);
			free_str(temp);
		}
		if (array[i + 1])
		{
			temp = result;
			result = ft_strjoin(temp, " ");
			free_str(temp);
		}
	}
	return (result);
}

char	*expand_variable_in_line(t_data *data, char *line)
{
	char	**words;
	char	*expand_line;
	int		i;

	words = NULL;
	words = ft_split(line, ' ');
	if (!words)
		return (NULL);
	i = 0;
	while (words[i])
	{
		if (ft_strchr(words[i], '$'))
		{
			words[i] = expand_heredoc_variables(data, words[i]);
			if (!words[i])
				return (NULL);
		}
		i++;
	}
	expand_line = build_string_from_array(words);
	free_env_array(words);
	return (expand_line);
}

bool	handle_null_line(char **line, t_in_out_fds *io, bool *success)
{
	if (*line == NULL)
	{
		display_error_message(
			"warning: here-document delimited by end-of-file: wanted",
			io->heredoc_delimiter, true);
		*success = true;
		return (false);
	}
	return (true);
}

bool	handle_delimiter_match(char **line, t_in_out_fds *io, bool *success)
{
	if (ft_strcmp(*line, io->heredoc_delimiter) == 0)
	{
		*success = true;
		return (false);
	}
	return (true);
}
