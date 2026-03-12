/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 10:46:39 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 10:49:03 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	set_all_ready(t_data *data)
{
	int	i;

	data->start_time = get_timestamp();
	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_mutex_lock(&data->philosophers[i].meal_mutex);
		data->philosophers[i].last_meal_time = data->start_time;
		pthread_mutex_unlock(&data->philosophers[i].meal_mutex);
		i++;
	}
	pthread_mutex_lock(&data->ready_mutex);
	data->all_ready = 1;
	pthread_mutex_unlock(&data->ready_mutex);
}

static int	start_threads(t_data *data, pthread_t *monitor)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)
	{
		if (pthread_create(&data->philosophers[i].thread, NULL,
				philosopher_routine, &data->philosophers[i]) != 0)
		{
			ft_error("Failed to create philosopher thread");
			set_sim_end(data);
			return (1);
		}
		i++;
	}
	if (pthread_create(monitor, NULL, monitor_routine, data) != 0)
	{
		ft_error("Failed to create monitor thread");
		set_sim_end(data);
		return (1);
	}
	set_all_ready(data);
	return (0);
}

static void	join_threads(t_data *data, pthread_t monitor)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_join(data->philosophers[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
}

int	main(int argc, char **argv)
{
	t_data		data;
	pthread_t	monitor;

	if (parse_arguments(argc, argv, &data) != 0)
		return (1);
	if (init_signal_pipe(&data) != 0)
		return (1);
	if (init_philosophers(&data) != 0)
		return (1);
	if (start_threads(&data, &monitor) != 0)
	{
		cleanup(&data);
		return (1);
	}
	join_threads(&data, monitor);
	cleanup(&data);
	return (0);
}
