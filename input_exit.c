/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 20:45:55 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 11:15:14 by ewu              ###   ########.fr       */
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
void ft_clean(t_philo *philo, t_data *data)
{
	int i;

	i = -1;
	while (++i < philo->phi_nbr)
	{
		mtx_action(&fork[i]);
		mtx_action(data->data_mtx, DESTROY);
		mtx_action(data->behav_mtx, DESTROY);
		mtx_action(&data->philo->mtx_phi, DESTROY);
	}
	free(data->philo);
	free(data->fork);
	free(data);
}