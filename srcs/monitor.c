/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 17:46:04 by jimmy             #+#    #+#             */
/*   Updated: 2026/02/26 12:04:24 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	*monitor_routine(void *arg)
{
	t_philo	*philos;
	t_data	*data;

	philos = (t_philo *)arg;
	data = philos[0].data;
	while (is_simulation_running(data))
	{
		if (check_philo_death(philos, data))
			return (NULL);
		if (check_all_ate(philos, data))
		{
			pthread_mutex_lock(&data->death_lock);
			data->all_ate_enough = 1;
			pthread_mutex_unlock(&data->death_lock);
			return (NULL);
		}
		usleep(100);
	}
	return (NULL);
}
