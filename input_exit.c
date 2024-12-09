/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 20:45:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 21:21:55 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * check '-'
 * check 'legit': space, symbol etc
 * check int_max: if len > 10,
 */
char	*ft_check_input(char *s)
{
	size_t	len;
	char	*result;

	len = 0;
	while ((*s >= 9 && *s <= 13) || *s == ' ')
		s++;
	if (*s == '+' || *s == '-')
	{
		if (*s == '+')
			s++;
		else if (*s == '-')
			ft_error("Negative Input is Invalid.\n");
	}
	result = s;
	while (*s)
	{
		if (!(*s >= '0' && *s <= '9'))
			ft_error("Non Numerical Input include.\n");
		s++;
	}
	return (result);
}

int	ft_atoi(char *s)
{
	char	*nbr;
	long	res;

	nbr = ft_check_input(s);
	res = 0;
	while (*nbr >= '0' && *nbr <= '9')
		res = res * 10 + (*(nbr++) - '0');
	if (res > 2147483647)
		ft_error("Input is too big.\n");
	return (res);
}

void ft_error(char *s)
{
	printf("%s", s);
	exit(EXIT_FAILURE);
}

//todo
void ft_clean(t_data *data, pthread_mutex_t *forks)
{
	int i;

	i = 0;
	mtx_action(&data->dead_mtx, DESTROY);
	mtx_action(&data->dead_mtx, DESTROY);
	mtx_action(&data->print_mtx, DESTROY);
	while (i++ < data->philo[0].phi_nbr)
		mtx_action(&forks[i], DESTROY);
	free(data->philo);
	free(data);
}
