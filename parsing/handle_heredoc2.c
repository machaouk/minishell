/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_heredoc2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 00:12:25 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/03 00:19:05 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	handle_variable_expansion(t_data *data, char **line,
									t_in_out_fds *io, bool *success)
{
	if (!io->heredoc_quotes && ft_strchr(*line, '$'))
	{
		*line = expand_variable_in_line(data, *line);
		if (!(*line))
		{
			free_str_null(line);
			*success = false;
			return (false);
		}
	}
	return (true);
}

bool	check_heredoc_line(t_data *data, char **line,
						t_in_out_fds *io, bool *success)
{
	if (!handle_null_line(line, io, success))
		return (false);
	if (!handle_delimiter_match(line, io, success))
		return (false);
	if (!handle_variable_expansion(data, line, io, success))
		return (false);
	return (true);
}

int	write_heredoc_input(t_data *data, t_in_out_fds *io, int fd)
{
	char	*line;
	bool	success;

	success = false;
	line = NULL;
	while (1)
	{
		line = readline(">");
		if (!check_heredoc_line(data, &line, io, &success))
			break ;
		ft_putendl_fd(line, fd);
		free_str_null(&line);
	}
	close(fd);
	free_str_null(&line);
	g_last_exit_code = 0;
	cleanup_shell_data(data, true);
	exit (0);
}

char	*get_delimiter(char *delim, bool *quotes)
{
	char	*stripped;
	int		i;

	*quotes = false;
	i = 0;
	stripped = ft_calloc(ft_strlen(delim) + 1, sizeof(char));
	if (!stripped)
		return (NULL);
	while (delim[i])
	{
		if (delim[i] == '\'' || delim[i] == '\"')
			*quotes = true;
		else
			stripped[ft_strlen(stripped)] = delim[i];
		i++;
	}
	return (stripped);
}

int	process_heredoc(t_data *data, t_cmd **last_cmd, t_separation **token_lst)
{
	t_separation	*token;
	t_in_out_fds	*red;
	int				i;

	token = *token_lst;
	i = 0;
	init_cmd_in_out(get_last_command(*last_cmd));
	red = new_node_redirection(REDIR_HEREDOC);
	if (!red)
		return (malloc_error("t_in_ut_fds"));
	red->heredoc_delimiter = get_delimiter(token->next->str,
			&(red->heredoc_quotes));
	link_node_redirection(&get_last_command(*last_cmd)->io_fds, red);
	if (data->is_ctrlc != 130)
	{
		fork_heredoc(data, red);
		set_signals();
	}
	if (token->next->next)
		token = token->next->next;
	else
		token = token->next;
	*token_lst = token;
	return (0);
}
