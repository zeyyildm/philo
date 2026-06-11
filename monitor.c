#include "philo.h"

static int	death_check(t_data *data, t_philo *philo, int i)
{
	pthread_mutex_lock(&data->eat_mutex);
	if (get_time() - philo[i].last_meal > data->time_to_die)
	{
		pthread_mutex_unlock(&data->eat_mutex);
		pthread_mutex_lock(&data->dead_mutex);
		data->is_dead = 1;
		pthread_mutex_unlock(&data->dead_mutex);
		pthread_mutex_lock(&data->p_mutex);
		printf("%lld %d died\n", get_time() - data->time_start, philo[i].id);
		pthread_mutex_unlock(&data->p_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->eat_mutex);
	return (0);
}

static int	all_eat(t_data *data)
{
	pthread_mutex_lock(&data->eat_mutex);
	if (data->must_eat != -1 && data->all_ate >= data->p_count)
	{
		pthread_mutex_unlock(&data->eat_mutex);
		pthread_mutex_lock(&data->dead_mutex);
		data->is_dead = 1;
		pthread_mutex_unlock(&data->dead_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->eat_mutex);
	return (0);
}

void	monitor(t_data *data, t_philo *philo)
{
	int	i;

	while (1)
	{
		i = 0;
		while (i < data->p_count)
		{
			if (death_check(data, philo, i))
				return ;
			if (all_eat(data))
				return ;
			i++;
		}
		usleep(500);
	}
}
