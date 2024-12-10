/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/08 16:18:19 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 07:51:48 by ewu              ###   ########.fr       */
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
		if (check_all_died(philo) == 1 || reach_min_meal(philo) == 1)
			break ;
	}
	return (val); //todo: or return philo? or NULL?
}

int ft_dead(t_philo *philo, size_t tm_die) //todo how about rm time var, try later
{
	pthread_mutex_lock(philo->meal_mtx);
	if (ft_gettime() - philo->last_meal_time >= tm_die
		&& philo->eating == 0)
	{
		pthread_mutex_unlock(philo->meal_mtx);
		return (1); // or return 1 as dead
	}
	pthread_mutex_unlock(philo->meal_mtx);
	return (0);
}

int check_all_died(t_philo *philo)
{
	int i;

	i = 0;
	while (i < philo[0].phi_nbr)
	{
		if (ft_dead(&philo[i], philo[i].time_die))
		{
			ft_print_behav(&philo[i], philo[i].id_phi, "dead");
			pthread_mutex_lock(philo[0].dead_mtx);
			*philo->dead = 1;
			pthread_mutex_unlock(philo[0].dead_mtx);
			return (1);
		}
		i++;
	}
	return (0);
}

int reach_min_meal(t_philo *philo)
{
	int i;
	int finish_nbr;

	i = 0;
	finish_nbr = 0;
	if (philo[0].min_meal == -1) // no para, unlimted eating
		return (0);
	while (i < philo[0].phi_nbr)
	{
		pthread_mutex_lock(philo[i].meal_mtx);
		if (philo[i].meal_nbr >= philo[i].min_meal)
			finish_nbr++;
		pthread_mutex_unlock(philo[i].meal_mtx);
		i++;
	}
	if (finish_nbr == philo[0].phi_nbr)
	{
		pthread_mutex_lock(philo[0].dead_mtx);
		*philo->dead = 1;
		pthread_mutex_unlock(philo[0].dead_mtx);
		return (1);
	}
	return (0);
}

	// set_bool(philo->dead_mtx, philo->dead, true);
	// mtx_action(&philo->mtx_phi, UNLOCK); // need to switch order with L-81?
	// tm_pass = ft_gettime(MS) - tm_cur / 1000; //tm_cur is US, cvt to MS
	// if (tm_pass > (philo->data->time_die / 1000))
	// 	return (true);
	// else
