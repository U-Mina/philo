/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 21:13:26 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 08:01:13 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_finish(t_philo *philo)
{
	pthread_mutex_lock(philo->dead_mtx);
	if (*philo->dead == 1)
	{
		pthread_mutex_unlock(philo->dead_mtx);
		return (1);
	}
	pthread_mutex_unlock(philo->dead_mtx);
	return (0);
}

/**
 * priority for taking fork, avoid everyone pick fork simutaneousely
 * set philo behaviour
 */
void	*ft_behav(void *val)
{
	t_philo	*philo;

	philo = (t_philo *)val;
	if (philo->id_phi % 2 == 0)
		ft_usleep(1);
	while (!ft_finish(philo))
	{
		ft_eat(philo);
		ft_sleep(philo);
		ft_think(philo);
	}
	return (val); // or return val?
}

int	thread_create(t_data *data, pthread_mutex_t *forks)
{
	int			i;
	pthread_t	monitor;

	if (pthread_create(&monitor, NULL, &ft_monitor, data->philo) != 0)
	{
		write(2, "Fail to create thread.\n", 24);
		ft_clean(data, forks);
	}
	i = 0;
	while (i < data->philo[0].phi_nbr) // or: data->philo->phi_nbr?
	{
		if (pthread_create(&data->philo[i].thread_id, NULL, &ft_behav,
				&data->philo[i]) != 0)
		{
			write(2, "Fail in creating thread.\n", 26);
			ft_clean(data, forks);
		}
		i++;
	}
	i = 0;
	if (pthread_join(monitor, NULL) != 0)
		ft_error("Error in joining.\n");
	while (i < data->philo[0].phi_nbr)
	{
		if (pthread_join(data->philo[i].thread_id, NULL) != 0)
			ft_clean(data, forks);
		i++;
	}
	return (0);
}
/**
1st para: ptr to P1 var
2nd para: NULL make it default
3rd: the function it gonna exe,
so we pass 'testft' (fuction is passed as "&)
4th: the argument for the ft we passed
*/

/**
 * mutext safe: init safely with error check
 * use enum (struct s_opcode) operation code
 */
// static void	mtx_check(int retval)
// {
// 	if (retval != 0)
// 		ft_error("Mutex Failed.\n");
// }

// void	mtx_action(pthread_mutex_t *mtx, int ACTION)
// {
// 	if (ACTION == INIT)
// 		mtx_check(pthread_mutex_init(mtx, NULL));
// 	else if (ACTION == LOCK)
// 		mtx_check(pthread_mutex_lock(mtx));
// 	else if (ACTION == UNLOCK)
// 		mtx_check(pthread_mutex_unlock(mtx));
// 	else if (ACTION == DESTROY)
// 		mtx_check(pthread_mutex_destroy(mtx));
// 	else
// 		ft_error("Invalid Mutex Command.\n");
// }
/**
 * malloc safe, to malloc, check null and free and set NULL
 * size_t is the return type of 'sizeof'
 */
// void *malloc_safe(size_t size)
// {
// 	void* res;

// 	res = malloc(size);
// 	if (!res)
// 		ft_error("Malloc Failed!");
// 	return (res);
// }

// /**
//  * thread safe
//  */
// void thread_safe(pthread_t *thread, void *(*foo)(void *), void *data,
	// t_opcode opcode);
// void ft_err_th();

// static void thread_check(int retval, int ACTION)
// {
// 	if (retval == 0)
// 		return ;
// 	else
// 		ft_error("Mutex Failed.\n");
// }
// void thread_action(pthread_t *thread, int ACTION)
// {

// }