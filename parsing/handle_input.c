/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 22:27:23 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 22:27:23 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	open_file(t_in_out_fds *io, char *file, char *original_filename)
{
	int	word_count;

	if (file && !original_filename)
	{
		io->filename = NULL;
		return (0);
	}
	word_count = 1;
	if (original_filename && original_filename[0] == '$')
		word_count = count_words(file);
	if (word_count != 1 || !file)
	{
		io->filename = NULL;
		return (0);
	}
	io->filename = ft_strdup(file);
	return (0);
}

t_in_out_fds	*new_node_redirection(t_redirections type)
{
	t_in_out_fds	*new;

	new = malloc(sizeof(t_in_out_fds));
	if (!new)
		return (NULL);
	new->type = type;
	new->filename = NULL;
	new->fd = -1;
	new->heredoc_delimiter = NULL;
	new->heredoc_quotes = false;
	new->next = NULL;
	return (new);
}

void	link_node_redirection(t_in_out_fds **head, t_in_out_fds	*new_node)
{
	t_in_out_fds	*current;

	if (*head == NULL)
		*head = new_node;
	else
	{
		current = *head;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
}

int	count_words(char *str)
{
	int			i;
	int			words;
	bool		in_word;

	i = 0;
	words = 0;
	in_word = false;
	if (!str)
		return (0);
	while (str[i])
	{
		if (!in_word && str[i] != ' ')
		{
			in_word = true;
			words++;
		}
		else if (str[i] == ' ')
			in_word = false;
		i++;
	}
	return (words);
}

int	handle_input_redirection(t_cmd **last_cmd, t_separation **token_lst)
{
	t_separation	*temp;
	t_cmd			*cmd;
	t_in_out_fds	*red;
	int				i;

	temp = *token_lst;
	i = 0;
	cmd = get_last_command(*last_cmd);
	init_cmd_in_out(cmd);
	red = new_node_redirection(REDIR_IN);
	if (!red)
		return (malloc_error("t_in_out_fds"));
	i = open_file(red, temp->next->str, temp->next->str_copy);
	link_node_redirection(&cmd->io_fds, red);
	if (temp->next->next)
		temp = temp->next->next;
	else
		temp = temp->next;
	*token_lst = temp;
	return (i);
}
