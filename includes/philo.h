/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 12:39:47 by jaimega2          #+#    #+#             */
/*   Updated: 2026/02/23 14:24:46 by jaimega2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

/*======================"STRUCTS"====================== */
typedef struct s_data
{
	int				num_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat_count;
	long			start_time;
	int				someone_died;
	int				all_ate_enough;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	death_lock;
	pthread_mutex_t	*forks;
}	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	meal_lock;
	t_data			*data;
}	t_philo;

/*======================"PARSING"====================== */
int		parse_args(int ac, char **av, t_data *data);
int		ft_atoi(const char *str);
int		validate_positive_int(const char *str);
int		validate_args_format(int ac, char **av);
int		validate_ranges(t_data *data);
int		parse_optional_arg(int ac, char **av, t_data *data);
/*======================="INIT"======================== */
int		init_data(t_data *data);
int		init_forks(t_data *data);
int		init_philos(t_philo **philos, t_data *data);
void	init_philo_data(t_philo *philo, int i, t_data *data);
int		init_philo_mutex(t_philo *philos, int i);
/*====================="SIMULATION"==================== */
int		start_simulation(t_philo *philos, t_data *data);
void	*philo_routine(void *arg);
void	*monitor_routine(void *arg);
int		check_philo_death(t_philo *philos, t_data *data);
int		check_all_ate(t_philo *philos, t_data *data);
/*====================="ACCTIONS"====================== */
void	philo_eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	philo_think(t_philo *philo);
void	take_forks(t_philo *philo);
void	drop_forks(t_philo *philo);
/*======================="UTILS"======================= */
long	get_time(void);
void	ft_usleep(long milliseconds);
void	print_status(t_philo *philo, char *status);
int		is_simulation_running(t_data *data);
int		check_death(t_philo *philo);
/*======================"CLEANUP"====================== */
void	cleanup(t_philo *philos, t_data *data);
void	destroy_mutexes(t_data *data);

#endif