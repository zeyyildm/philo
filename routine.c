#include "philo.h"

void	start_simulation(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->p_count)
	{
		pthread_create(&philos[i].thread, NULL, routine, &philos[i]);
		i++;
	}
	monitor(data, philos);
	i = 0;
	while (i < data->p_count)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
}

static void	*handle_single_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_thread(philo, "has taken a left fork");
	ft_usleep(philo->data->time_to_die, philo->data);
	print_thread(philo, "died");
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}

static void	p_take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_thread(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	print_thread(philo, "has taken a fork");
}

static void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->eat_mutex);
	philo->last_meal = get_time();
	philo->eat_count++;
	pthread_mutex_unlock(&philo->data->eat_mutex);
	print_thread(philo, "is eating");
	ft_usleep(philo->data->time_to_eat, philo->data);
	if (philo->data->must_eat != -1
		&& philo->eat_count == philo->data->must_eat)
	{
		pthread_mutex_lock(&philo->data->eat_mutex);
		philo->data->all_ate++;
		pthread_mutex_unlock(&philo->data->eat_mutex);
	}
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->p_count == 1)
		return (handle_single_philo(philo));
	if (philo->id % 2 == 0)
		usleep(500);
	while (!is_dead(philo))
	{
		p_take_forks(philo);
		eat(philo);
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		print_thread(philo, "is sleeping");
		ft_usleep(philo->data->time_to_sleep, philo->data);
		print_thread(philo, "is thinking");
	}
	return (NULL);
}
