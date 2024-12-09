/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/08 16:18:19 by ewu               #+#    #+#             */
/*   Updated: 2024/12/09 12:42:59 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * (1) check all threads running/synchro
// mtx_action(data->data_mtx, LOCK);
// check = data->wk_nbr;
// mtx_action(data->data_mtx, UNLOCK);
// while (!(check == data->phi_nbr)) // mtx needed? //done
// 	;
 */
void	*ft_monitor(void *val)
{
	int i;
	long check;
	t_philo *philo;

	i = 0;
	philo = (t_philo *)val;
	// while (!ft_finish(philo))
	if ()
	{
		
	}
	while (i++ < philo->phi_nbr)
	{
		if (ft_dead(&philo[i]) || reach_min_meal(philo))//debug
		{
			// ft_print_behav(&philo[i], DIED);
			// ft_print_behav(philo->philo + i, DIED); 
			set_bool(&philo->dead_mtx, &philo->dead, true);
		}
	}
	return (NULL);
}

bool ft_dead(t_philo *philo)
{
	size_t tm_die;
	
	if (get_bool(&philo->meal_mtx, &philo->full))
		return (false); // the philo ate min_meal nbr already
	mtx_action(&philo->meal_mtx, LOCK);
	tm_die = ft_gettime(MS) - philo->last_meal_time;
	if (tm_die >= philo->time_die)
		return (mtx_action(&philo->meal_mtx, UNLOCK), true);
		return (false);
}

bool reach_min_meal(t_philo *philo)
{
	int i;
	int finish_nbr;

	i = 0;
	finish_nbr = 0;
	if (philo[0].min_meal == -1) // no para, unlimted eating
		return (false);
	while (i++ < philo->min_meal)
	{
		mtx_action(philo[i].meal_mtx, LOCK);
		if (philo[i].meal_nbr >= philo[i].min_meal)
			finish_nbr++;
		mtx_action(philo[i].meal_mtx, UNLOCK);
	}
	if (finish_nbr == philo->phi_nbr)
	{
		set_bool(&philo->dead_mtx, &philo->dead, true);
		// mtx_action(philo->dead_mtx, LOCK);
		// *philo->dead = true; //set as true
		// mtx_action(philo->dead_mtx, UNLOCK);
		return (true);
	}
	return (false);
}

	// mtx_action(&philo->mtx_phi, UNLOCK); // need to switch order with L-81?
	// tm_pass = ft_gettime(MS) - tm_cur / 1000; //tm_cur is US, cvt to MS
	// if (tm_pass > (philo->data->time_die / 1000))
	// 	return (true);
	// else
