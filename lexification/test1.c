/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 21:31:49 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 21:31:49 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_token_list(t_separation **token_list)
{
	t_separation	*tmp;

	while (*token_list)
	{
		tmp = *token_list;
		*token_list = (*token_list)->next;
		free(tmp->str);
		free(tmp->str_copy);
		free(tmp);
	}
	*token_list = NULL;
}

t_separation	*ft_new_token(char *str, char *str_backup,
		int type, int status)
{
	t_separation	*new_token;

	new_token = malloc(sizeof(t_separation));
	if (!new_token)
		return (NULL);
	new_token->str = str;
	new_token->str_copy = str_backup;
	new_token->is_var = false;
	new_token->type = type;
	new_token->status = status;
	new_token->join = false;
	new_token->prev = NULL;
	new_token->next = NULL;
	new_token->quoted = false;
	new_token->var_expand = false;
	new_token->expand_quoted = false;
	new_token->is_env_quoted = false;
	new_token->save_value = NULL;
	return (new_token);
}

void	add_token(t_separation **lst, t_separation *new_token)
{
	t_separation	*start;

	start = *lst;
	if (!start)
	{
		*lst = new_token;
		return ;
	}
	if (lst && *lst && new_token)
	{
		while (start->next != NULL)
			start = start->next;
		start->next = new_token;
		new_token->prev = start;
	}
}

char	*extract_separator(char *str, int index, int len)
{
	int		i;
	char	*sep;

	sep = malloc(sizeof(char) * (len + 1));
	if (!sep)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sep[i] = str[index + i];
		i++;
	}
	sep[i] = '\0';
	return (sep);
}

int	malloc_separator(t_separation **token_lst,
	char *str, int index, int type)
{
	int				len;
	char			*sep;
	t_separation	*new_tok;

	len = 1;
	if (type == APPEND || type == HEREDOC)
		len = 2;
	sep = extract_separator(str, index, len);
	if (!sep)
		return (1);
	new_tok = ft_new_token(sep, NULL, type, DFLT);
	if (!new_tok)
	{
		free(sep);
		return (1);
	}
	add_token(token_lst, new_tok);
	return (0);
}
