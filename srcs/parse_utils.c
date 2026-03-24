/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 14:15:40 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/26 13:05:01 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	validate_args_format(int ac, char **av)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (!validate_positive_int(av[i]))
		{
			printf("Error: All numbers must be integers\n");
			return (1);
		}
		i++;
	}
	return (0);
}

int	validate_ranges(t_data *data)
{
	if (data->num_philos < 1 || data->num_philos > 200)
	{
		printf("Error: Philos must been between 1 & 200\n");
		return (1);
	}
	if (data->time_to_die < 60 || data->time_to_eat < 60
		|| data->time_to_sleep < 60)
	{
		printf("Error: Times must been >= 60 ms\n");
		return (1);
	}
	return (0);
}

int	parse_optional_arg(int ac, char **av, t_data *data)
{
	if (ac == 6)
	{
		if (!validate_positive_int(av[5]))
		{
			printf("Error: number of meals must be a positive integer\n");
			return (1);
		}
		data->must_eat_count = ft_atoi(av[5]);
		if (data->must_eat_count < 1)
		{
			printf("Error: Value must been >= 1\n");
			return (1);
		}
	}
	else
		data->must_eat_count = -1;
	return (0);
}
