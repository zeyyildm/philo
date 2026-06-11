#include "philo.h"

void	destroy_mutexes(t_data *data)
{
	pthread_mutex_destroy(&data->dead_mutex);
	pthread_mutex_destroy(&data->p_mutex);
	pthread_mutex_destroy(&data->eat_mutex);
}

void	cleanup(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->p_count)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free(data->forks);
	destroy_mutexes(data);
}
