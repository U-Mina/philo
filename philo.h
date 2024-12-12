/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:09:45 by ewu               #+#    #+#             */
/*   Updated: 2024/12/12 22:18:04 by ewu              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define MAX_CASE 250

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 * id_phi is the number id, start from (index+1)
 * id_phi == nbr_phi
 */
typedef struct s_philo
{
	pthread_t		thread;
	int				phi_id;
	int				eating;
	int				meal_nbr;
	int				min_meal;
	int				phi_nbr;
	int				*dead_flg;
	size_t			last_meal_time;
	size_t			time_die;
	size_t			time_eat;
	size_t			time_sleep;
	size_t			start_time;
	pthread_mutex_t	*r_fork;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*dead_mtx;
	pthread_mutex_t	*meal_mtx;
	pthread_mutex_t	*print_mtx;
}					t_philo;

typedef struct s_data
{
	int				dead_flg;
	t_philo			*philo;
	pthread_mutex_t	meal_mtx;
	pthread_mutex_t	print_mtx;
	pthread_mutex_t	dead_mtx;
}					t_data;

//int
int	ft_check_input(char **av);
void para_init(t_philo *philo, char **av);
void	data_init(t_philo *philo, t_data *data,	pthread_mutex_t *forks, char **av);
void	lock_init(t_philo *philo, t_data *data, pthread_mutex_t *forks);
// void				parsing(t_philo *philo, char **av);
// void				philo_init(t_philo *philo, t_data *data,
// 						pthread_mutex_t *forks, char **av);
// void				data_init(t_data *data, t_philo *philo);
// void				ft_forks(int phi_nbr, pthread_mutex_t *forks);

// monitor
void				*ft_monitor(void *val);
int					check_all_died(t_philo *philo);
int					reach_min_meal(t_philo *philo);
int					ft_dead(t_philo *philo);
int					ft_finish(t_philo *philo);

//behaviour
void				ft_eat(t_philo *philo);
void				ft_think(t_philo *philo);
void				ft_sleep(t_philo *philo);
// void					ft_one_eat(t_philo *philo);

//create utils
void *ft_thread_behav(void *val);
void ft_create_thread(t_data *data, pthread_mutex_t *forks);
//oid *malloc_safe(size_t size);


//io and exit
int					ft_atoi(char *s);
void ft_print_behav(int phi_id, char *s, t_philo *philo);
void				ft_error(char *s);
void ft_clean(t_data *data, pthread_mutex_t *forks);
//void				ft_clean(t_philo *philo, pthread_mutex_t *forks, pthread_mutex_t *dead_mtx);

//philo.c (main)

//time
size_t				ft_gettime(void);
int				ft_usleep(size_t tm);

#endif
// data int and main

// safe create
// void					mtx_action(pthread_mutex_t *mtx, int ACTION);

// monitor

// safe malloc
// void					*malloc_safe(size_t size);

// setter and getter (to fit 25 lines)
// void					set_bool(pthread_mutex_t *mtx, bool *dst, bool flag);
// bool					get_bool(pthread_mutex_t *mtx, bool *flag);

// input and exit

// void				ft_check_syn(t_data *data);

// time

// philo utils
// void					ft_preparation(t_data *data);
// void					*ft_one_philo(t_philo *philo);
// void					*ft_dining(void *val);
// bool					ft_dead(t_philo *philo);

// philo behav


// typedef enum s_behav
// {
// 	EAT,
// 	SLEEP,
// 	THINK,
// 	TAKE_F,
// 	DIED
// }						t_behav;

// // enum for clearer code
// typedef enum
// {
// 	// CREATE,
// 	// JOIN,
// 	// DETACH,
// 	INIT,
// 	LOCK,
// 	UNLOCK,
// 	DESTROY
// }						ACTION;

// typedef enum s_time
// {
// 	MS, // milliseconds
// 	US  // microseconds
// }						t_time;