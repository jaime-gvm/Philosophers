/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 16:12:41 by jimmy             #+#    #+#             */
/*   Updated: 2026/02/23 13:56:12 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	destroy_mutexes(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&data->death_lock);
	pthread_mutex_destroy(&data->write_lock);
	while (data->num_philos > i)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free(data->forks);
}

void	cleanup(t_philo *philos, t_data *data)
{
	int	i;

	i = 0;
	while (data->num_philos > i)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	i = 0;
	while (data->num_philos > i)
	{
		pthread_mutex_destroy(&philos[i].meal_lock);
		i++;
	}
	free(philos);
	destroy_mutexes(data);
}
