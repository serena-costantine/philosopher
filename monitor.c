/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 11:05:57 by scostant          #+#    #+#             */
/*   Updated: 2026/02/18 14:45:34 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_philosopher *p)
{
	long	time;
	long	last_meal;
	long	margin;

	pthread_mutex_lock(&p->meal_mutex);
	last_meal = p->last_meal_time;
	pthread_mutex_unlock(&p->meal_mutex);
	time = get_timestamp();
	margin = 15;
	if ((time - last_meal) >= p->data->time_to_die + margin)
	{
		set_sim_end(p->data);
		pthread_mutex_lock(&p->data->print_mutex);
		printf("%ld %d died\n", time - p->data->start_time, p->id);
		pthread_mutex_unlock(&p->data->print_mutex);
		return (1);
	}
	return (0);
}

static int	check_meals(t_data *data)
{
	int	i;
	int	full_count;
	int	meals;

	full_count = 0;
	if (data->must_eat_count == -1)
		return (0);
	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_mutex_lock(&data->philosophers[i].meal_mutex);
		meals = data->philosophers[i].meals_eaten;
		pthread_mutex_unlock(&data->philosophers[i].meal_mutex);
		if (meals >= data->must_eat_count)
			full_count++;
		i++;
	}
	if (full_count == data->number_of_philosophers)
	{
		set_sim_end(data);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (!get_all_ready(data))
		usleep(100);
	while (!get_sim_end(data))
	{
		if (check_signal_pipe(data))
			return (NULL);
		i = 0;
		while (i < data->number_of_philosophers && !get_sim_end(data))
		{
			if (check_death(&data->philosophers[i]))
				return (NULL);
			i++;
		}
		if (check_meals(data))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
