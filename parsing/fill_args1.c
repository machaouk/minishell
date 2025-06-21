/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 22:49:15 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 22:49:15 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_token_args(t_separation *node)
{
	int	count;

	count = 0;
	while (node && (node->type == WORD || node->type == VAR))
	{
		count++;
		node = node->next;
	}
	return (count);
}

int	initialize_default_args(t_separation **token_node, t_cmd *cmd)
{
	int				i;
	int				nb_args;
	t_separation	*temp;

	i = 0;
	temp = *token_node;
	nb_args = count_token_args(temp);
	cmd->args = malloc(sizeof(char *) * (nb_args + 2));
	if (!cmd->args)
		return (FAILURE);
	temp = *token_node;
	i = 0;
	cmd->args[i] = ft_strdup(cmd->command);
	i++;
	while (temp->type == WORD || temp->type == VAR)
	{
		cmd->args[i] = ft_strdup(temp->str);
		i++;
		temp = temp->next;
	}
	cmd->args[i] = NULL;
	*token_node = temp;
	return (SUCCESS);
}

int	copy_existing_args1(int existing_len, char **new_args, t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd->args[i] && i < existing_len)
	{
		new_args[i] = ft_strdup(cmd->args[i]);
		if (!new_args[i])
			return (-1);
		i++;
	}
	return (i);
}

int	copy_tokens_to_args(char **new_args, t_separation *current, int i)
{
	int		j;
	char	**split;

	while (current && (current->type == WORD || current->type == VAR))
	{
		if (current->quoted && current->expand_quoted)
			new_args[i++] = ft_strdup(current->str);
		else if (current->type == VAR
			&& has_space(current->str) && !current->expand_quoted)
		{
			split = ft_split(current->str, ' ');
			if (!split)
				return (-1);
			j = 0;
			while (split[j])
				new_args[i++] = ft_strdup(split[j++]);
		}
		else
			new_args[i++] = ft_strdup(current->str);
		current = current->next;
	}
	new_args[i] = NULL;
	return (0);
}

char	**extend_args_with_tokens(int existing_len, char **new_args,
	t_cmd *cmd, t_separation **token_node)
{
	t_separation	*current;
	int				i;

	current = *token_node;
	i = copy_existing_args1(existing_len, new_args, cmd);
	if (i == -1)
		return (NULL);
	if (copy_tokens_to_args(new_args, current, i) == -1)
		return (NULL);
	return (new_args);
}
