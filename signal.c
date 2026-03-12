/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 10:04:59 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 10:08:39 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	g_sig_pipe_w = -1;

static void	signal_handler(int signum)
{
	char	c;

	(void)signum;
	c = 'x';
	if (g_sig_pipe_w != -1)
		write(g_sig_pipe_w, &c, 1);
}

int	init_signal_pipe(t_data *data)
{
	if (pipe(data->sig_pipe) == -1)
		return (ft_error("Pipe creation failed"));
	fcntl(data->sig_pipe[0], F_SETFL, O_NONBLOCK);
	g_sig_pipe_w = data->sig_pipe[1];
	signal(SIGINT, signal_handler);
	signal(SIGQUIT, signal_handler);
	return (0);
}

int	check_signal_pipe(t_data *data)
{
	char	buf;

	if (read(data->sig_pipe[0], &buf, 1) > 0)
	{
		set_sim_end(data);
		return (1);
	}
	return (0);
}
