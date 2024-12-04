/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_check.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 21:13:26 by ewu               #+#    #+#             */
/*   Updated: 2024/12/03 21:25:54 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * a safe malloc create ft, to malloc, check null and free and set NULL
 */


/**
 * pthread safe
 */
void ft_safe_ptd(pthread_t *thread, void *(*foo)(void *), void *data, t_opcode opcode)
void ft_err_ptd()

/**
 * mutext safe
 * enum 
 */
void ft_safe_mtx() //use enum (struct s_opcode) operation code
void ft_error_mtx()
