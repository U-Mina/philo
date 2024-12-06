/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dining.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 22:35:42 by ewu               #+#    #+#             */
/*   Updated: 2024/12/06 16:45:51 by ewu              ###   ########.fr       */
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
void	ft_preparation(t_data *data)
{
	int	i;

	i = 0;
	if (data->min_meal == 0)
		return ;
	else if (data->phi_nbr == 1)
		// todo extra
		ft_one_philo();
	else // create all thread
	{
		while (i++ < data->phi_nbr)
		{
			if (pthread_create(&data->philo[i].thread_id, NULL, &ft_dining,
					&data->philo[i]) != 0)
				ft_error("Error in creating thread/philosoper.\n");
		}
	}
	// start dinner
	data->start_time = timestamp(MS);
	// thread are ready, set the bool 'all thread ready' to true
	//set mtx here to avid multiple thread try to modify 'synchro'
	mtx_action(data->data_mtx, LOCK);
	data->synchro = true;
	mtx_action(data->data_mtx, UNLOCK);
	i = 0;
	while (i++ < data->phi_nbr)
	{
		if (pthread_join(data->philo[i].thread_id, NULL != 0))
			ft_error("Error in joining.\n");
	}
}

//use setter and getter???
void ft_check_syn(t_data *data)
{
	bool check;

	mtx_action(data->data_mtx, LOCK);
	check = data->synchro;
	mtx_action(data->data_mtx, UNLOCK);
	while (!check)
		;
}

/**
 * (1) wait all thread, synchronoize
 * (2) endless loop
 */
void	*ft_dining(t_philo *philo) //just pass 't_data *data' ?
{
	t_data	*data;

	ft_check_syn(data);
	while (!ft_finish(philo->data))
	{
		// check: (1) full? --> break ;
		if (philo->full)
			break ;
		// (2) eat
		ft_eat(philo);
		// (3) sleep
		ft_sleep(philo);
		// (4) think
		ft_think(philo);
	}
	return (NULL);
}

/**
1st para: ptr to P1 var
2nd para: NULL make it default
3rd: the function it gonna exe,
so we pass 'testft' (fuction is passed as "&)
4th: the argument for the ft we passed
*/