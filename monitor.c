/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/08 16:18:19 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 06:22:56 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * (1) check all threads running/synchro
// mtx_action(data->data_mtx, LOCK);
// check = data->wk_nbr;
// mtx_action(data->data_mtx, UNLOCK);
// while (!(check == data->phi_nbr)) // mtx needed? //done
// set_bool(&philo->dead_mtx, &philo->dead, true);
// 	;
 */
void	*ft_monitor(void *val)
{
	t_philo *philo;

	philo = (t_philo *)val;
	while (1)
	{
		if (check_all_died(philo) || reach_min_meal(philo))//debug
			break ;
	}
	return (val); //todo: or return philo? or NULL?
}

bool ft_dead(t_philo *philo)
{
	size_t tm_die;

	tm_die = philo->time_die;
	mtx_action(philo->meal_mtx, LOCK);
	if (ft_gettime() - philo->last_meal_time >= philo->time_die
		&& philo->eating != true)
		return (mtx_action(philo->meal_mtx, UNLOCK), true); // or return 1 as dead
	return (false);
}
/**
* set_bool(philo->dead_mtx, philo->dead, true); //set dead flg as true/1
// pthread_mutex_lock(philo[0].dead_mtx);
// pthread_mutex_unlock(philo[0].dead_mtx);
*/
bool check_all_died(t_philo *philo)
{
	int i;

	i = 0;
	while (i++ < philo[0].phi_nbr)
	{
		if (ft_dead(&philo[i]))
		{
			ft_print_behav(&philo[i], philo[i].id_phi, "dead");
			mtx_action(philo[0].dead_mtx, LOCK);
			*philo->dead = true;
			mtx_action(philo[0].dead_mtx, UNLOCK);
			return (true);
		}
	}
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
	while (i++ < philo[0].phi_nbr)
	{
		mtx_action(philo[i].meal_mtx, LOCK);
		if (philo[i].meal_nbr >= philo[i].min_meal)
			finish_nbr++;
		mtx_action(philo[i].meal_mtx, UNLOCK);
	}
	if (finish_nbr == philo[0].phi_nbr)
	{
		mtx_action(philo[0].dead_mtx, LOCK);
		*philo->dead = true;
		mtx_action(philo[0].dead_mtx, UNLOCK);
		return (true);
	}
	return (false);
}

	// set_bool(philo->dead_mtx, philo->dead, true);
	// mtx_action(&philo->mtx_phi, UNLOCK); // need to switch order with L-81?
	// tm_pass = ft_gettime(MS) - tm_cur / 1000; //tm_cur is US, cvt to MS
	// if (tm_pass > (philo->data->time_die / 1000))
	// 	return (true);
	// else
