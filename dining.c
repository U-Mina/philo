/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dining.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 22:35:42 by ewu               #+#    #+#             */
/*   Updated: 2024/12/08 17:51:04 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * monitor: constantly check dead philo
 * (1) no meal, return
 * (2) if only 1 PHILO - seperate care
 * (3) create all threads/philo
	- a monitor thread (searc for death)
	- sychronization -> simutaneously
 * (4) pthread_join (wait)
 // create all thread, call enum: safe_pthread ft
 */
void	ft_preparation(t_data *data) //dinner_start
{
	int	i;

	i = 0;
	if (data->min_meal == 0)
		return ;
	else if (data->phi_nbr == 1) // todo extra
		ft_one_philo(data->philo);
	else // create all thread
	{
		while (i++ < data->phi_nbr)
		{
			if (pthread_create(&data->philo[i].thread_id, NULL, &ft_dining,
					&data->philo[i]) != 0)
				ft_error("Error in creating thread/philosoper.\n");
		}
	}
	// create the monitor thread
	if (pthread_create(&data->monitor, NULL, &ft_monitor, data) != 0)
		ft_error("Error in creating thread/philosoper.\n");
	// start dinner
	data->start_time = ft_gettime(MS);
	// thread are ready, set the bool 'all thread ready' to true
	// set mtx here to avid multiple thread try to modify 'synchro'
	set_bool(data->data_mtx, &data->synchro, true);
	// mtx_action(data->data_mtx, LOCK);
	// data->synchro = true;
	// mtx_action(data->data_mtx, UNLOCK);
	i = 0;
	while (i++ < data->phi_nbr)
	{
		if (pthread_join(data->philo[i].thread_id, NULL) != 0)
			ft_error("Error in joining.\n");
	}
}

/**
 * (1) wait all thread, synchronoize
 * (2) endless loop
 */
void	*ft_dining(void *val) // just pass 't_data *data' ?
{
	t_philo *philo;
	
	philo = (t_philo*) val;
	// or directly pass 'data'
	//spinlock
	ft_check_syn(philo->data); 
	//set last meal time
	mtx_action(&philo->mtx_phi, LOCK);
	philo->last_meal_time = ft_gettime(MS);
	mtx_action(&philo->mtx_phi, UNLOCK);
	//synch with monitor thread
	mtx_action(philo->data->data_mtx, LOCK);
	philo->data->wk_nbr++;
	mtx_action(philo->data->data_mtx, UNLOCK);
	// todo will this change value locally only or whole prog??
	// should be genera, its thread
	while (!ft_finish(philo->data))
	{
		if (philo->full) // check: (1) full? --> break ;
			break ;
		ft_eat(philo);
		ft_print_behav(philo, SLEEP);
		ft_usleep(philo->data->time_sleep, philo->data);
		ft_think(philo);
	}
	return (NULL);
}

// use setter and getter???
void	ft_check_syn(t_data *data)
{
	bool	check;

	mtx_action(data->data_mtx, LOCK);
	get_bool(data->data_mtx, &data->synchro);
	check = data->synchro;
	mtx_action(data->data_mtx, UNLOCK);
	while (!check)
		;
}

/**
 * (1) take fork (mtx 2 forks)
 * (2) print, eat, update 'last_meal_time', update 'meal_nbr',
	update bool 'full'
 * (3) release fork
 */
void	ft_eat(t_philo *philo)
{
	mtx_action(&philo->first_fork->fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	mtx_action(&philo->sed_fork->fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	mtx_action(&philo->mtx_phi, LOCK);
	philo->last_meal_time = ft_gettime(MS);
	philo->meal_nbr++;
	mtx_action(&philo->mtx_phi, UNLOCK);
	ft_print_behav(philo, EAT);
	ft_usleep(philo->data->time_eat, philo->data);
	if (philo->meal_nbr == philo->data->min_meal) // && min_meal >0 check ??
	{
		mtx_action(&philo->mtx_phi, LOCK);
		philo->full = true;
		mtx_action(&philo->mtx_phi, UNLOCK);
	}
	mtx_action(&philo->first_fork->fork, UNLOCK);
	mtx_action(&philo->sed_fork->fork, UNLOCK);
	// finish eating, release fork
}

/**
 * same with ft_dining, synchr - update last meal - update working thread nbr
 * lock First fork
 */
void *ft_one_philo(t_philo *philo)
{
	mtx_action(&philo->mtx_phi, CREATE);
	
	ft_check_syn(philo->data);
	set_val(&philo->mtx_phi, &philo->last_meal_time, ft_gettime(MS));
	mtx_action(philo->data->data_mtx, LOCK);
	philo->data->wk_nbr++;
	mtx_action(philo->data->data_mtx, UNLOCK);
	
//mtx_action(&philo->first_fork->fork, LOCK);
	ft_print_behav(philo, TAKE_F);
	while (!ft_finish(philo->data))
		usleep(200);
	return (NULL);
}

/**
1st para: ptr to P1 var
2nd para: NULL make it default
3rd: the function it gonna exe,
so we pass 'testft' (fuction is passed as "&)
4th: the argument for the ft we passed
*/