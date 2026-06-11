/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   init.c                                                        :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: zeynepyildirim <zeynepyildirim@student.42istan        +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/06/11 16:04:58 by zeynepyildi                  #+#    #+#              */
/*   Updated: 2026/06/11 16:04:58 by zeynepyildi                 ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "philo.h"

static int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->p_count);
	if (!data->forks)
		return (write(2, "Error: malloc failed\n", 21), 0);
	i = 0;
	while (i < data->p_count)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (write(2, "Error: mutex init failed\n", 25), 0);
		i++;
	}
	return (1);
}

static int	init_mutexes(t_data *data)
{
	if (pthread_mutex_init(&data->dead_mutex, NULL) != 0)
		return (write(2, "Error: mutex init failed\n", 25), 0);
	if (pthread_mutex_init(&data->p_mutex, NULL) != 0)
		return (write(2, "Error: mutex init failed\n", 25), 0);
	if (pthread_mutex_init(&data->eat_mutex, NULL) != 0)
		return (write(2, "Error: mutex init failed\n", 25), 0);
	return (1);
}

void	init_philos(t_philo *philos, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->p_count)
	{
		philos[i].id = i + 1;
		philos[i].eat_count = 0;
		philos[i].last_meal = data->time_start;
		philos[i].left_fork = &data->forks[i];
		philos[i].right_fork = &data->forks[(i + 1) % data->p_count];
		philos[i].data = data;
		i++;
	}
}

int	init_data(int ac, char **av, t_data *data)
{
	data->p_count = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	data->must_eat = -1;
	if (ac == 6)
		data->must_eat = ft_atoi(av[5]);
	data->is_dead = 0;
	data->all_ate = 0;
	data->time_start = 0;
	if (data->p_count < 1 || data->p_count > 200)
		return (write(2, "Error: invalid philosopher count\n", 32), 0);
	
	if (data->must_eat != -1 && data->must_eat < 1)
		return (write(2, "Error: meal count must be positive\n", 34), 0);
	return (1);
}

int	init_all(int ac, char **av, t_data *data, t_philo **philos)
{
	if (!init_data(ac, av, data))
		return (0);
	if (!init_mutexes(data))
		return (0);
	if (!init_forks(data))
		return (destroy_mutexes(data), 0);
	*philos = malloc(sizeof(t_philo) * data->p_count);
	if (!*philos)
		return (cleanup(data), 0);
	data->time_start = get_time();
	init_philos(*philos, data);
	return (1);
}