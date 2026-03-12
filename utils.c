/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 11:02:54 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 11:00:47 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	get_sim_end(t_data *data)
{
	int	end;

	pthread_mutex_lock(&data->sim_mutex);
	end = data->simulation_end;
	pthread_mutex_unlock(&data->sim_mutex);
	return (end);
}

void	set_sim_end(t_data *data)
{
	pthread_mutex_lock(&data->sim_mutex);
	data->simulation_end = 1;
	pthread_mutex_unlock(&data->sim_mutex);
}

int	get_all_ready(t_data *data)
{
	int	ready;

	pthread_mutex_lock(&data->ready_mutex);
	ready = data->all_ready;
	pthread_mutex_unlock(&data->ready_mutex);
	return (ready);
}

long	get_timestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	print_state(t_philosopher *p, char *message)
{
	long	time;

	pthread_mutex_lock(&p->data->print_mutex);
	if (!get_sim_end(p->data) || __builtin_strcmp(message, "died") == 0)
	{
		time = get_timestamp() - p->data->start_time;
		printf("%ld %d %s\n", time, p->id, message);
	}
	pthread_mutex_unlock(&p->data->print_mutex);
}
