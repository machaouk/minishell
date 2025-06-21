/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util2_lexification.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 21:01:48 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 21:01:48 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_error_end_after_redir_or_pipe(t_separation *temp)
{
	if ((temp->type >= INPUT && temp->type <= APPEND) || temp->type == PIPE)
	{
		if (temp->next == NULL || temp->next->type == END)
		{
			display_error_message(
				"syntax error near unexpected token",
				"newline", true);
			return (FAILURE);
		}
	}
	return (SUCCESS);
}

int	check_errors_rep(t_separation **token_lst)
{
	t_separation	*temp;

	temp = *token_lst;
	while (temp)
	{
		if (check_errors_part_one(temp) == FAILURE)
		{
			g_last_exit_code = 2;
			return (FAILURE);
		}
		if (has_consecutive_ops(temp))
		{
			display_error_message(
				"syntax error near unexpected token",
				temp->str, true);
			g_last_exit_code = 2;
			return (FAILURE);
		}
		temp = temp->next;
	}
	return (SUCCESS);
}

size_t	ft_strlen(const char *s)
{
	size_t	j;

	j = 0;
	while (s[j] != '\0')
		j++;
	return (j);
}

char	*ft_strdup(const char *s)
{
	size_t	i;
	char	*mem;
	size_t	len;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	mem = (char *)malloc(sizeof(char) * (len + 1));
	if (!mem)
		return (0);
	i = 0;
	while (i < len)
	{
		mem[i] = s[i];
		i++;
	}
	mem[i] = '\0';
	return (mem);
}
