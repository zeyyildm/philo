/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zeynepyildirim <zeynepyildirim@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 16:03:31 by zeynepyildi       #+#    #+#             */
/*   Updated: 2026/06/11 16:03:32 by zeynepyildi      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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