/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 09:55:24 by scostant          #+#    #+#             */
/*   Updated: 2026/02/16 10:49:03 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>
# include <errno.h>
# include <ctype.h>
# include <signal.h>
# include <fcntl.h>

typedef struct s_data	t_data;

typedef struct s_philosopher
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	int				is_eating;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	meal_mutex;
	t_data			*data;
}	t_philosopher;

struct s_data
{
	int				number_of_philosophers;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	int				simulation_end;
	long			start_time;
	t_philosopher	*philosophers;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	sim_mutex;
	int				all_ready;
	pthread_mutex_t	ready_mutex;
	int				sig_pipe[2];
};

int		parse_arguments(int argc, char **argv, t_data *data);
int		init_data(t_data *data, int argc, char **argv);
int		init_philosophers(t_data *data);

void	*philosopher_routine(void *arg);

void	*monitor_routine(void *arg);

void	take_forks(t_philosopher *p);
void	release_forks(t_philosopher *p);
void	perform_eating(t_philosopher *p);
void	perform_sleeping(t_philosopher *p);

void	start_eating(t_philosopher *p, long eating_start);
void	finish_eating(t_philosopher *p);

long	get_timestamp(void);
void	print_state(t_philosopher *p, char *message);
int		get_sim_end(t_data *data);
void	set_sim_end(t_data *data);
int		get_all_ready(t_data *data);

void	cleanup(t_data *data);
int		ft_error(char *message);
int		init_signal_pipe(t_data *data);
int		check_signal_pipe(t_data *data);

#endif
