/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating_helpers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 12:50:00 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 10:04:59 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	start_eating(t_philosopher *p, long eating_start)
{
	pthread_mutex_lock(&p->meal_mutex);
	p->is_eating = 1;
	p->last_meal_time = eating_start;
	pthread_mutex_unlock(&p->meal_mutex);
	print_state(p, "is eating");
}

void	finish_eating(t_philosopher *p)
{
	pthread_mutex_lock(&p->meal_mutex);
	p->meals_eaten += 1;
	p->is_eating = 0;
	pthread_mutex_unlock(&p->meal_mutex);
}
