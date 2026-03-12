/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 12:22:11 by scostant          #+#    #+#             */
/*   Updated: 2026/02/18 14:45:34 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	take_forks(t_philosopher *p)
{
	if (p->id % 2 == 0)
	{
		pthread_mutex_lock(p->right_fork);
		print_state(p, "has taken a fork");
		pthread_mutex_lock(p->left_fork);
		print_state(p, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(p->left_fork);
		print_state(p, "has taken a fork");
		pthread_mutex_lock(p->right_fork);
		print_state(p, "has taken a fork");
	}
}

void	release_forks(t_philosopher *p)
{
	pthread_mutex_unlock(p->left_fork);
	pthread_mutex_unlock(p->right_fork);
}

void	perform_eating(t_philosopher *p)
{
	long	eating_start;
	long	remaining;

	eating_start = get_timestamp();
	start_eating(p, eating_start);
	remaining = p->data->time_to_eat;
	while (remaining > 0)
	{
		if (get_sim_end(p->data))
			break ;
		usleep(100);
		remaining = p->data->time_to_eat
			- (get_timestamp() - eating_start);
	}
	finish_eating(p);
}

void	perform_sleeping(t_philosopher *p)
{
	long	start;
	long	remaining;

	print_state(p, "is sleeping");
	start = get_timestamp();
	remaining = p->data->time_to_sleep;
	while (remaining > 0)
	{
		if (get_sim_end(p->data))
			break ;
		usleep(100);
		remaining = p->data->time_to_sleep
			- (get_timestamp() - start);
	}
}
