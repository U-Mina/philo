/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ewu <ewu@student.42heilbronn.de>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 14:09:45 by ewu               #+#    #+#             */
/*   Updated: 2024/12/10 08:07:34 by ewu              ###   ########.fr       */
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

typedef struct s_philo	t_philo;
typedef struct s_data	t_data;

/**
 * take: num of philo; time_to_die; time_to_eat; time_to_sleep;
 * [num of philo must eat]
 */
// typedef struct s_fork
// {
// 	pthread_mutex_t	fork;
// 	long int id_fork; // debug
// }					t_fork;

/**
 * id_phi is the number id, start from (index+1)
 * id_phi == nbr_phi
 */
typedef struct s_philo
{
	pthread_t			thread_id;
	int					id_phi;
	int eating; // is eating
	int					meal_nbr;
	int					phi_nbr;
	int					min_meal;
	int					*dead;
	// bool				full;
	size_t last_meal_time; // to keep track of last eat time, not die
	size_t				time_die;
	size_t				time_eat;
	size_t				time_sleep;
	size_t				start_time;
	pthread_mutex_t		*r_fork;
	pthread_mutex_t		*l_fork;
	pthread_mutex_t		*meal_mtx;
	pthread_mutex_t		*print_mtx;
	pthread_mutex_t		*dead_mtx;
	// bool			end;
}						t_philo;

// /**
//  * phi_nbr == number of philo
//  * meal nbr == the optional input of min_meal
//  */
typedef struct s_data
{
	int					dead_flg;
	// actual nbr of thread being init
	// long int		min_meal;
	// bool			end;
	// bool 			synchro; // all thread syn-ed?
	// t_fork			*fork;
	t_philo				*philo;
	pthread_mutex_t		meal_mtx;
	pthread_mutex_t		print_mtx;
	pthread_mutex_t		dead_mtx;
}						t_data;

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

// data int and main
void					parsing(t_philo *philo, char **av);
void					philo_init(t_philo *philo, t_data *data,
							pthread_mutex_t *forks, char **av);
void					data_init(t_data *data, t_philo *philo);
void					ft_forks(int phi_nbr, pthread_mutex_t *forks);

// safe create
// void					mtx_action(pthread_mutex_t *mtx, int ACTION);
int						ft_finish(t_philo *philo);
void					*ft_behav(void *val);
int						thread_create(t_data *data, pthread_mutex_t *forks);

// monitor
void					*ft_monitor(void *val);
int						ft_dead(t_philo *philo, size_t tm_die);
int						check_all_died(t_philo *philo);
int						reach_min_meal(t_philo *philo);

// safe malloc
// void					*malloc_safe(size_t size);

// setter and getter (to fit 25 lines)
// void					set_bool(pthread_mutex_t *mtx, bool *dst, bool flag);
// bool					get_bool(pthread_mutex_t *mtx, bool *flag);

// input and exit
//bool					ft_check_input(char *s);
int						ft_atoi(char *s);
void					ft_error(char *s);
void					ft_clean(t_data *data, pthread_mutex_t *forks);


// void				ft_check_syn(t_data *data);

// time
size_t					ft_gettime(void); 
void					ft_usleep(size_t tm);

// philo utils
// void					ft_preparation(t_data *data);
// void					*ft_one_philo(t_philo *philo);
// void					*ft_dining(void *val);
// bool					ft_dead(t_philo *philo);

// philo behav
void					ft_print_behav(t_philo *philo, int nb, char *s);
void					ft_eat(t_philo *philo);
// void					ft_one_eat(t_philo *philo);
void					ft_think(t_philo *philo);
void					ft_sleep(t_philo *philo);

#endif