/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/08 16:18:19 by ewu               #+#    #+#             */
/*   Updated: 2024/12/08 16:18:40 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * (1) check all threads running/synchro
 */
void	*ft_monitor(void *val)
{
	int i;
	long check;
	t_data *data;

	i = 0;
	data = (t_data *)val;
	mtx_action(data->data_mtx, LOCK);
	check = data->wk_nbr;
	mtx_action(data->data_mtx, UNLOCK);
	while (!(check == data->phi_nbr)) // mtx needed? //done
		;
	while (!ft_finish(data))
	{
		while (i++ < data->phi_nbr && !ft_finish(data))
		{
			if (ft_starve(data->philo + i))//debug
			{
				set_bool(data->data_mtx, &data->end, true);
				// mtx_action(data->data_mtx, LOCK);
				// data->end = true;
				// mtx_action(data->data_mtx, UNLOCK);
				ft_print_behav(data->philo + i, DIED); 
				//debug '&' or not?
			}
		}
	}
	return (NULL);
}

bool ft_starve(t_philo *philo)
{
	long tm_pass;
	long tm_cur;
	
	if (get_bool(&philo->mtx_phi, &philo->full))
		return (false); // the philo ate min_meal nbr already
	mtx_action(&philo->mtx_phi, LOCK);
	tm_cur = philo->last_meal_time;
	mtx_action(&philo->mtx_phi, UNLOCK); // need to switch order with L-81?
	tm_pass = ft_gettime(MS) - tm_cur / 1000; //tm_cur is US, cvt to MS
	if (tm_pass > (philo->data->time_die / 1000))
		return (true);
	else
		return (false);
}
