/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 14:15:30 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/23 14:15:32 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	init_philo_data(t_philo *philo, int i, t_data *data)
{
	philo->id = i + 1;
	philo->meals_eaten = 0;
	philo->last_meal_time = 0;
	philo->data = data;
	philo->left_fork = &data->forks[i];
	philo->right_fork = &data->forks[(i + 1) % data->num_philos];
}

int	init_philo_mutex(t_philo *philos, int i)
{
	if (pthread_mutex_init(&philos[i].meal_lock, NULL) != 0)
	{
		while (i > 0)
		{
			i--;
			pthread_mutex_destroy(&philos[i].meal_lock);
		}
		free(philos);
		printf("Error: failed to initialize philos mutexes\n");
		return (1);
	}
	return (0);
}
