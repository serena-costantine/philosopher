/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 11:07:43 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 10:49:03 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	cleanup_forks(t_data *data)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->number_of_philosophers)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
		data->forks = NULL;
	}
}

static void	cleanup_philosophers(t_data *data)
{
	int	i;

	if (data->philosophers)
	{
		i = 0;
		while (i < data->number_of_philosophers)
		{
			pthread_mutex_destroy(&data->philosophers[i].meal_mutex);
			i++;
		}
		free(data->philosophers);
		data->philosophers = NULL;
	}
}

void	cleanup(t_data *data)
{
	cleanup_forks(data);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->sim_mutex);
	pthread_mutex_destroy(&data->ready_mutex);
	if (data->sig_pipe[0] != -1)
		close(data->sig_pipe[0]);
	if (data->sig_pipe[1] != -1)
		close(data->sig_pipe[1]);
	cleanup_philosophers(data);
}
