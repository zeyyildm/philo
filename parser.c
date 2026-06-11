/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   parser.c                                                      :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: zeynepyildirim <zeynepyildirim@student.42istan        +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/06/11 16:05:34 by zeynepyildi                  #+#    #+#              */
/*   Updated: 2026/06/11 16:05:34 by zeynepyildi                 ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "philo.h"

static int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

static int	is_valid_arg(const char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	ft_atoi(const char *ptr)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	if (ptr[i] == '+')
		i++;
	while (ptr[i] && ft_isdigit(ptr[i]))
	{
		result = result * 10 + (ptr[i] - '0');
		if (result > 2147483647)
			return (-1);
		i++;
	}
	return ((int)result);
}

int	arg_parser(int ac, char **av)
{
    int	i;

    if (ac < 5 || ac > 6)
        return (write(2, "Error: wrong number of arguments\n", 33), 0);
    i = 1;
   while (i < ac)
	{
		if (!is_valid_arg(av[i]))
			return (write(2, "Error: invalid argument\n", 24), 0);
		if (i < 5 && ft_atoi(av[i]) <= 0)
			return (write(2, "Error: argument must be > 0\n", 28), 0);
		i++;
	}
    return (1);
}