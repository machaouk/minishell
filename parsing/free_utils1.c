/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 23:51:46 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/02 23:51:46 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_in_out(t_in_out_fds **io)
{
	t_in_out_fds	*t;

	while (*io)
	{
		if ((*io)->heredoc_delimiter)
		{
			free_str_null(&(*io)->heredoc_delimiter);
		}
		if ((*io)->filename)
			free_str_null(&(*io)->filename);
		if ((*io)->fd != -1)
		{
			close((*io)->fd);
			(*io)->fd = -1;
		}
		t = (*io)->next;
		free((*io));
		(*io) = t;
	}
	free(*io);
}

void	free_string_array(char **array)
{
	int	i;

	i = 0;
	if (!array)
		return ;
	if (array)
	{
		while (array[i])
		{
			if (array[i])
			{
				free_str_null(&array[i]);
				array[i] = NULL;
			}
			i++;
		}
		free(array);
		array = NULL;
	}
}

void	close_files_descriptors(t_cmd *cmds, bool should_close)
{
	t_in_out_fds	*tmp;

	if (cmds->io_fds)
	{
		tmp = cmds->io_fds;
		while (tmp)
		{
			if (tmp->fd != -1)
			{
				close(tmp->fd);
				tmp->fd = -1;
			}
			tmp = tmp->next;
		}
	}
}

void	free_env_list(t_env **list)
{
	t_env	*p;

	if (list == NULL || *list == NULL)
		return ;
	while (*list != NULL)
	{
		p = (*list)->next;
		if ((*list)->name)
		{
			free((*list)->name);
			(*list)->name = NULL;
		}
		if ((*list)->value)
		{
			free((*list)->value);
			(*list)->value = NULL;
		}
		free(*list);
		*list = p;
	}
	free(*list);
	*list = NULL;
}

void	free_env_array(char **env_arr)
{
	int	i;

	if (!env_arr)
		return ;
	i = 0;
	while (env_arr[i])
	{
		free_str_null(&env_arr[i]);
		env_arr[i] = NULL;
		i++;
	}
	free(env_arr);
}
