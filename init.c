/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 10:51:11 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 10:49:03 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_error(char *message)
{
	printf("Error: %s\n", message);
	return (1);
}

static int	init_mutexes(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t)
			* data->number_of_philosophers);
	if (!data->forks)
		return (ft_error("Malloc failed for forks"));
	i = 0;
	while (i < data->number_of_philosophers)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (ft_error("Mutex init failed"));
		i++;
	}
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (ft_error("Print mutex init failed"));
	if (pthread_mutex_init(&data->sim_mutex, NULL) != 0)
		return (ft_error("Sim mutex init failed"));
	if (pthread_mutex_init(&data->ready_mutex, NULL) != 0)
		return (ft_error("Ready mutex init failed"));
	data->all_ready = 0;
	return (0);
}

static int	init_philosopher(t_data *data, int i)
{
	data->philosophers[i].id = i + 1;
	data->philosophers[i].meals_eaten = 0;
	data->philosophers[i].last_meal_time = data->start_time;
	data->philosophers[i].is_eating = 0;
	data->philosophers[i].data = data;
	data->philosophers[i].left_fork = &data->forks[i];
	data->philosophers[i].right_fork
		= &data->forks[(i + 1) % data->number_of_philosophers];
	if (pthread_mutex_init(&data->philosophers[i].meal_mutex, NULL) != 0)
		return (ft_error("Meal mutex init failed"));
	return (0);
}

int	init_philosophers(t_data *data)
{
	int	i;

	if (init_mutexes(data) != 0)
		return (1);
	data->philosophers = malloc(sizeof(t_philosopher)
			* data->number_of_philosophers);
	if (!data->philosophers)
		return (ft_error("Malloc failed for philosophers"));
	data->start_time = get_timestamp();
	i = 0;
	while (i < data->number_of_philosophers)
	{
		if (init_philosopher(data, i) != 0)
			return (1);
		i++;
	}
	return (0);
}
