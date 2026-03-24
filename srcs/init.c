/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 09:56:56 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/23 14:15:17 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	init_data(t_data *data)
{
	data->someone_died = 0;
	data->all_ate_enough = 0;
	data->start_time = 0;
	if (pthread_mutex_init(&data->write_lock, NULL) != 0)
	{
		printf("Error: mutex initialization failed (write_lock)\n");
		return (1);
	}
	if (pthread_mutex_init(&data->death_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&data->write_lock);
		printf("Error: mutex initialization failed (death_lock)\n");
		return (1);
	}
	return (0);
}

int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philos);
	if (!data->forks)
	{
		printf("Error: memory allocation failed (fork mutexes)\n");
		return (1);
	}
	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			while (i > 0)
			{
				i--;
				pthread_mutex_destroy(&data->forks[i]);
			}
			free(data->forks);
			printf("Error: failed to initialize fork mutexes\n");
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_philos(t_philo **philos, t_data *data)
{
	int	i;

	*philos = malloc(sizeof(t_philo) * data->num_philos);
	if (!*philos)
	{
		printf("Error: memory allocation failed (philosophers array)\n");
		return (1);
	}
	i = 0;
	while (i < data->num_philos)
	{
		init_philo_data(&(*philos)[i], i, data);
		if (init_philo_mutex(*philos, i) != 0)
			return (1);
		i++;
	}
	return (0);
}
