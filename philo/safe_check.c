/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 21:13:26 by ewu               #+#    #+#             */
/*   Updated: 2024/12/06 15:43:37 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * malloc safe, to malloc, check null and free and set NULL
 * size_t is the return type of 'sizeof'
 */
void *malloc_safe(size_t size)
{
	void* res;

	res = malloc(size);
	if (!res)
		ft_error("Malloc Failed!");
	return (res);
}

// /**
//  * thread safe
//  */
// void thread_safe(pthread_t *thread, void *(*foo)(void *), void *data, t_opcode opcode);
// void ft_err_th();

/**
 * mutext safe: init safely with error check
 * use enum (struct s_opcode) operation code
 */
static void mtx_check(int retval, int ACTION)
{
	if (retval == 0)
		return ;
	else
		ft_error("Mutex Failed.\n");
}
 
void mtx_action(pthread_mutex_t *mtx, int ACTION)
{
	if (ACTION == INIT)
		mtx_check(pthread_mutex_init(mtx, NULL), ACTION);
	else if (ACTION == LOCK)
		mtx_check(pthread_mutex_lock(mtx), ACTION);
	else if (ACTION == UNLOCK)
		mtx_check(pthread_mutex_unlock(mtx), ACTION);
	else if (ACTION == DESTROY)
		mtx_check(pthread_mutex_destroy(mtx), ACTION);
	else
		ft_error("Invalid Mutex Command.\n");
}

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