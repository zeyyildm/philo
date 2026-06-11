/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   main.c                                                        :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: zeynepyildirim <zeynepyildirim@student.42istan        +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/06/11 16:05:27 by zeynepyildi                  #+#    #+#              */
/*   Updated: 2026/06/11 16:05:27 by zeynepyildi                 ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data	data;
	t_philo	*philos;

	if (!arg_parser(ac, av))
		return (1);
	if (!init_all(ac, av, &data, &philos))
		return (1);

	// start_simulation(&data, philos);
	// cleanup(&data, philos);
	return (0);
}