#include "philo.h"

int	main(int ac, char **av)
{
	t_data	data;
	t_philo	*philos;

	if (!arg_parser(ac, av))
		return (1);
	if (!init_all(ac, av, &data, &philos))
		return (1);
	start_simulation(&data, philos);
	cleanup(&data);
	free(philos);
	return (0);
}
