/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 10:08:31 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/04 10:14:32 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHER_H
# define PHILOSOPHER_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_data
{
	int				nb;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_required;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	int				stop;
	long			initial_time;
	pthread_mutex_t	death;
}				t_data;

struct	s_philo;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	pthread_mutex_t	meals_eaten_mutex;
	long			last_meal;
	int				is_dead;
	t_data			*dt;
	struct s_philo	*next;
}				t_philo;

/*
**  FONCTIONS
*/
void			init(t_data *data, char **values, int argc);
void			*routine(void *arg);
void			*monitoring(void *arg);

/*
**  ROUTINE UTILS
*/
int				lock_forks_pair(t_philo *phi);
int				lock_forks_odd(t_philo *phi);
void			eating(t_philo *phi, struct timeval time);
void			thinking(t_philo *phi);
void			sleeping(t_philo *phi);
int				is_dead(t_philo *phi);

/*
**  CLEAN EXIT
*/
void			clean_exit(pthread_t *threads, t_data *dt,
					pthread_t monitor, t_philo *head);

/*
**  UTILS
*/
int				ft_atoi(const char *ch);
int				is_valid_args(char **argv);
long			get_time(t_philo *philo);
int				args_error_handler(int argc, char **argv);
void			print_take_fork(t_philo *phi);

/*
**  THREADS
*/
void			launch_thread(t_philo *philo, pthread_t **tab);
void			launch_monitoring(t_philo *philo, pthread_t *monitor);
void			join_thread(pthread_t *tab, int id);
void			join_monitor(pthread_t *monitor);

#endif