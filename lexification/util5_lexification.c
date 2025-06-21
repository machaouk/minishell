/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util5_lexification.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-02 21:35:04 by machaouk          #+#    #+#             */
/*   Updated: 2025-06-02 21:35:04 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*extract_word(char *str, int start, int index)
{
	char	*word;
	int		i;

	i = 0;
	word = malloc(sizeof(char) * (index - start + 1));
	if (!word)
		return (NULL);
	while (start < index)
		word[i++] = str[start++];
	word[i] = '\0';
	return (word);
}

int	loop(char *str, char quotes)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != quotes)
	{
		if (str[i] == '$')
			return (0);
		i++;
	}
	return (1);
}

int	loop_var_expand(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
			return (0);
		i++;
	}
	return (1);
}
