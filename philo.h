/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   philo.h                                                       :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: zeynepyildirim <zeynepyildirim@student.42istan        +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/06/11 16:05:36 by zeynepyildi                  #+#    #+#              */
/*   Updated: 2026/06/11 16:05:36 by zeynepyildi                 ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

typedef struct s_data
{
    int p_count;
    int is_dead;
    int must_eat;
    int all_ate;
    long long time_to_die;
    long long time_to_eat;
    long long time_to_sleep;
    long long time_start;
    pthread_mutex_t dead_mutex;
    pthread_mutex_t p_mutex;
    pthread_mutex_t *forks;
    pthread_mutex_t eat_mutex;

} t_data;

typedef struct s_philo
{
    int id;
    int eat_count;
    long long last_meal;
    pthread_t thread;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    t_data *data;

} t_philo;


int arg_parser(int ac, char **av);
int	init_all(int ac, char **av, t_data *data, t_philo **philos);
void	cleanup(t_data *data);
void	destroy_mutexes(t_data *data);
long long	get_time(void);
void	print_thread(t_philo *philo, char *msg);
int	ft_atoi(const char *ptr);

#endif