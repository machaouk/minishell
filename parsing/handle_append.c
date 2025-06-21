/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_append.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 00:03:09 by zelgharb          #+#    #+#             */
/*   Updated: 2025/06/03 00:03:09 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_append_redirection(t_cmd **last_cmd, t_separation **token_lst)
{
	t_separation		*temp;
	t_cmd				*cmd;
	t_in_out_fds		*red;
	int					i;

	temp = *token_lst;
	i = 0;
	cmd = get_last_command(*last_cmd);
	init_cmd_in_out(cmd);
	red = new_node_redirection(REDIR_APPEND);
	if (!red)
		return (malloc_error("t_in_ut_fds"));
	i = open_file(red, temp->next->str, temp->next->str_copy);
	link_node_redirection(&cmd->io_fds, red);
	if (temp->next && temp->next->next)
		temp = temp->next->next;
	else
		temp = temp->next;
	*token_lst = temp;
	return (i);
}
