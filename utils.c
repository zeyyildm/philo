#include "philo.h"

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}

void	print_thread(t_philo *philo, char *msg)
{
	pthread_mutex_lock(&philo->data->p_mutex);
	if (!philo->data->is_dead)
		printf("%lld %d %s\n", get_time() - philo->data->time_start, philo->id,
			msg);
	pthread_mutex_unlock(&philo->data->p_mutex);
}

void	ft_usleep(long long ms, t_philo *philo)
{
	long long	start;

	start = get_time();
	while (get_time() - start < ms)
	{
		if (is_dead(philo))
			break ;
		usleep(500);
	}
}

int	is_dead(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->data->dead_mutex);
	dead = philo->data->is_dead;
	pthread_mutex_unlock(&philo->data->dead_mutex);
	return (dead);
}
