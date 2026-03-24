/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 14:07:49 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/23 13:58:51 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	main(int ac, char **av)
{
	t_data	data;
	t_philo	*philos;

	if (parse_args(ac, av, &data) != 0)
		return (1);
	if (init_data(&data) != 0)
		return (1);
	if (init_forks(&data) != 0)
		return (1);
	if (init_philos(&philos, &data))
	{
		destroy_mutexes(&data);
		return (1);
	}
	if (start_simulation(philos, &data) != 0)
	{
		cleanup(philos, &data);
		return (1);
	}
	cleanup(philos, &data);
	return (0);
}
