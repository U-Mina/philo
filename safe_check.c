/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 21:13:26 by ewu               #+#    #+#             */
/*   Updated: 2024/12/04 18:14:50 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * a safe malloc create ft, to malloc, check null and free and set NULL
 */


/**
 * pthread safe
 */
void ft_safe_th(pthread_t *thread, void *(*foo)(void *), void *data, t_opcode opcode);
void ft_err_th();

/**
 * mutext safe
 * enum
 * //use enum (struct s_opcode) operation code
 */
void ft_safe_mtx(pthread_mutex_t *mtx, int action)
{
	if (action == LOCK)
		pthread_mutex_lock(mtx);
}
void ft_error_mtx()
