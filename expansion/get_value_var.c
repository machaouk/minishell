/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_value_var.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 22:13:04 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 22:34:11 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	does_var_exist(t_env *env, char *var)
{
	while (env)
	{
		if (ft_strcmp(env->name, var) == 0 && env->value)
			return (0);
		env = env->next;
	}
	return (1);
}

char	*find_env_var(t_env *env, char *var)
{
	while (env)
	{
		if (ft_strcmp(env->name, var) == 0 && env->value)
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

void	process_characters(const char *str, char *result, int *i, int *j)
{
	int	in_word;

	in_word = 0;
	while (str[*i])
	{
		if (!isspace(str[*i]))
		{
			result[(*j)++] = str[*i];
			in_word = 1;
		}
		else if (in_word)
		{
			result[(*j)++] = ' ';
			in_word = 0;
			while (isspace(str[*i + 1]))
				(*i)++;
		}
		(*i)++;
	}
}

char	*clean_spaces(const char *str)
{
	int		len;
	char	*result;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!str)
		return (NULL);
	len = strlen(str);
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	while (isspace(str[i]))
		i++;
	process_characters(str, result, &i, &j);
	if (j > 0 && result[j - 1] == ' ')
		j--;
	result[j] = '\0';
	return (result);
}

char	*get_existing_env_value(t_separation *token, t_env *env_list, char *var)
{
	char	*value;

	if (token)
		token->is_var = true;
	if (token && token->type == HEREDOC)
		value = ft_strdup(find_env_var(env_list, var));
	else if (!token || !token->quoted || !token->expand_quoted)
		value = clean_spaces(find_env_var(env_list, var));
	else
		value = ft_strdup(find_env_var(env_list, var));
	if (contains_quotes(value))
	{
		token->is_env_quoted = true;
		if (value)
			token->save_value = ft_strdup(value);
		else
			token->save_value = NULL;
	}
	return (value);
}
