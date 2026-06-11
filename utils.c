/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   utils.c                                                       :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: zeynepyildirim <zeynepyildirim@student.42istan        +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/06/11 16:05:42 by zeynepyildi                  #+#    #+#              */
/*   Updated: 2026/06/11 16:05:42 by zeynepyildi                 ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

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
        printf("%lld %d %s\n", get_time() - philo->data->time_start,
            philo->id, msg);
    pthread_mutex_unlock(&philo->data->p_mutex);
}