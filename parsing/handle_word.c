/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 22:16:35 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 22:16:35 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	has_space(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == ' ')
			return (true);
		i++;
	}
	return (false);
}

t_separation	*create_token_list(char **tokens)
{
	t_separation	*token_list;
	t_separation	*new_token;
	int				i;

	token_list = NULL;
	if (tokens[1])
		token_list = ft_new_token(ft_strdup(tokens[1]), NULL, WORD, DFLT);
	i = 1;
	while (tokens[++i])
	{
		new_token = ft_new_token(ft_strdup(tokens[i]), NULL, WORD, DFLT);
		add_token(&token_list, new_token);
	}
	add_token(&token_list, ft_new_token(NULL, NULL, END, DFLT));
	return (token_list);
}

void	split_variable_command(t_cmd *last_cmd, const char *cmd_str)
{
	char			**tokens;
	t_separation	*token_list;
	t_separation	*tmp;

	tokens = ft_split(cmd_str, ' ');
	if (!tokens)
		return ;
	last_cmd->command = ft_strdup(tokens[0]);
	token_list = create_token_list(tokens);
	tmp = token_list;
	process_command_args(&token_list, last_cmd);
	clear_token_list(&tmp, &free_str);
	free_string_array(tokens);
}
