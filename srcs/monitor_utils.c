/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 14:17:37 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/26 12:12:33 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	check_philo_death(t_philo *philos, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		if (check_death(&philos[i]) == 1)
		{
			print_status(&philos[i], "died");
			pthread_mutex_lock(&data->death_lock);
			data->someone_died = 1;
			pthread_mutex_unlock(&data->death_lock);
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_all_ate(t_philo *philos, t_data *data)
{
	int	i;
	int	count;

	if (data->must_eat_count == -1)
		return (0);
	i = 0;
	count = 0;
	while (data->num_philos > i)
	{
		pthread_mutex_lock(&philos[i].meal_lock);
		if (philos[i].meals_eaten >= data->must_eat_count)
			count++;
		pthread_mutex_unlock(&philos[i].meal_lock);
		i++;
	}
	if (count == data->num_philos)
		return (1);
	return (0);
}
