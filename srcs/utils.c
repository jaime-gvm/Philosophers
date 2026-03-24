/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:35:48 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/26 12:14:05 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	ft_usleep(long milliseconds)
{
	long	start;

	start = get_time();
	while ((get_time() - start) < milliseconds)
		usleep (100);
}

void	print_status(t_philo *philo, char *status)
{
	long	timestamp;
	int		is_dead;

	pthread_mutex_lock(&philo->data->write_lock);
	pthread_mutex_lock(&philo->data->death_lock);
	is_dead = philo->data->someone_died;
	pthread_mutex_unlock(&philo->data->death_lock);
	if (is_dead == 1)
	{
		pthread_mutex_unlock(&philo->data->write_lock);
		return ;
	}
	timestamp = get_time() - philo->data->start_time;
	printf("%ld %d %s\n", timestamp, philo->id, status);
	pthread_mutex_unlock(&philo->data->write_lock);
}

int	is_simulation_running(t_data *data)
{
	int	running;

	pthread_mutex_lock(&data->death_lock);
	running = (!data->someone_died && !data->all_ate_enough);
	pthread_mutex_unlock(&data->death_lock);
	return (running);
}

int	check_death(t_philo *philo)
{
	long	current_time;
	long	time_since_meal;

	current_time = get_time();
	pthread_mutex_lock(&philo->meal_lock);
	time_since_meal = current_time - philo->last_meal_time;
	pthread_mutex_unlock(&philo->meal_lock);
	if (time_since_meal > philo->data->time_to_die)
		return (1);
	return (0);
}
