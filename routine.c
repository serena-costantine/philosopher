/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 11:04:05 by scostant          #+#    #+#             */
/*   Updated: 2026/02/18 14:13:51 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	should_stop(t_philosopher *p)
{
	int	stop;

	if (get_sim_end(p->data))
		return (1);
	stop = 0;
	if (p->data->must_eat_count != -1)
	{
		pthread_mutex_lock(&p->meal_mutex);
		stop = (p->meals_eaten >= p->data->must_eat_count);
		pthread_mutex_unlock(&p->meal_mutex);
	}
	return (stop);
}

static long	get_think_time(t_philosopher *p)
{
	long	think_time;

	if (p->data->number_of_philosophers % 2 == 0)
	{
		think_time = p->data->time_to_eat - p->data->time_to_sleep;
		if (think_time < 0)
			think_time = 0;
	}
	else
	{
		think_time = p->data->time_to_eat * 2 - p->data->time_to_sleep;
		if (think_time < 0)
			think_time = 0;
	}
	return (think_time);
}

static void	eat_sleep_think(t_philosopher *p)
{
	long	think_time;

	think_time = get_think_time(p);
	while (!should_stop(p))
	{
		take_forks(p);
		if (should_stop(p))
		{
			release_forks(p);
			return ;
		}
		perform_eating(p);
		release_forks(p);
		if (should_stop(p))
			return ;
		perform_sleeping(p);
		if (should_stop(p))
			return ;
		print_state(p, "is thinking");
		if (think_time > 0)
			usleep(think_time * 1000);
	}
}

static void	wait_all_ready(t_philosopher *p)
{
	while (!get_all_ready(p->data))
		usleep(100);
}

void	*philosopher_routine(void *arg)
{
	t_philosopher	*p;

	p = (t_philosopher *)arg;
	wait_all_ready(p);
	if (p->data->number_of_philosophers == 1)
	{
		print_state(p, "has taken a fork");
		while (!get_sim_end(p->data))
			usleep(100);
		return (NULL);
	}
	if (p->id % 2 == 0)
		usleep(p->data->time_to_eat * 1000);
	eat_sleep_think(p);
	return (NULL);
}
