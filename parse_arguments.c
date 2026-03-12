/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_arguments.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: scostant <scostant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 13:40:41 by scostant          #+#    #+#             */
/*   Updated: 2026/01/30 13:44:33 by scostant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_number(const char *str)
{
	if (!str || !*str)
		return (0);
	while (*str)
	{
		if (!isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}

static int	ft_atoi_strict(const char *str, int *out)
{
	long	val;

	errno = 0;
	val = strtol(str, NULL, 10);
	if (errno != 0 || val > INT_MAX || val < 0 || !is_number(str))
		return (0);
	*out = (int)val;
	return (1);
}

static int	parse_mandatory_args(int argc, char **argv, t_data *data)
{
	int	tmp;

	if (argc != 5 && argc != 6)
		return (ft_error("Wrong number of arguments"));
	if (!ft_atoi_strict(argv[1], &data->number_of_philosophers)
		|| data->number_of_philosophers < 1)
		return (ft_error("Invalid argument"));
	if (!ft_atoi_strict(argv[2], &tmp) || tmp == 0)
		return (ft_error("Invalid argument"));
	data->time_to_die = tmp;
	if (!ft_atoi_strict(argv[3], &tmp) || tmp == 0)
		return (ft_error("Invalid argument"));
	data->time_to_eat = tmp;
	if (!ft_atoi_strict(argv[4], &tmp) || tmp == 0)
		return (ft_error("Invalid argument"));
	data->time_to_sleep = tmp;
	return (0);
}

static int	parse_optional_args(int argc, char **argv, t_data *data)
{
	int	tmp;

	if (argc == 6)
	{
		if (!ft_atoi_strict(argv[5], &tmp) || tmp <= 0)
			return (ft_error("Invalid argument"));
		data->must_eat_count = tmp;
	}
	else
		data->must_eat_count = -1;
	data->simulation_end = 0;
	return (0);
}

int	parse_arguments(int argc, char **argv, t_data *data)
{
	if (parse_mandatory_args(argc, argv, data))
		return (1);
	if (parse_optional_args(argc, argv, data))
		return (1);
	return (0);
}
