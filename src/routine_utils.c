/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 15:25:36 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/04 10:54:29 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

int	lock_forks_pair(t_philo *phi)
{
	usleep(1000);
	pthread_mutex_lock(&phi->dt->forks[phi->id]);
	pthread_mutex_lock(&phi->dt->death);
	if (phi->dt->stop)
	{
		pthread_mutex_unlock(&phi->dt->forks[phi->id]);
		pthread_mutex_unlock(&phi->dt->death);
		return (1);
	}
	pthread_mutex_unlock(&phi->dt->death);
	print_take_fork(phi);
	pthread_mutex_lock(&phi->dt->forks[(phi->id + 1) % phi->dt->nb]);
	pthread_mutex_lock(&phi->dt->death);
	if (phi->dt->stop)
	{
		pthread_mutex_unlock(&phi->dt->forks[phi->id]);
		pthread_mutex_unlock(&phi->dt->forks[(phi->id + 1) % phi->dt->nb]);
		pthread_mutex_unlock(&phi->dt->death);
		return (1);
	}
	pthread_mutex_unlock(&phi->dt->death);
	print_take_fork(phi);
	return (0);
}

int	lock_forks_odd(t_philo *phi)
{
	pthread_mutex_lock(&phi->dt->forks[(phi->id + 1) % phi->dt->nb]);
	pthread_mutex_lock(&phi->dt->death);
	if (phi->dt->stop)
	{
		pthread_mutex_unlock(&phi->dt->forks[(phi->id + 1) % phi->dt->nb]);
		pthread_mutex_unlock(&phi->dt->death);
		return (1);
	}
	pthread_mutex_unlock(&phi->dt->death);
	print_take_fork(phi);
	pthread_mutex_lock(&phi->dt->forks[phi->id]);
	pthread_mutex_lock(&phi->dt->death);
	if (phi->dt->stop)
	{
		pthread_mutex_unlock(&phi->dt->forks[(phi->id + 1) % phi->dt->nb]);
		pthread_mutex_unlock(&phi->dt->forks[phi->id]);
		pthread_mutex_unlock(&phi->dt->death);
		return (1);
	}
	pthread_mutex_unlock(&phi->dt->death);
	print_take_fork(phi);
	return (0);
}

void	eating(t_philo *phi, struct timeval time)
{
	long	last_meal;

	pthread_mutex_lock(&phi->dt->death);
	gettimeofday(&time, NULL);
	phi->last_meal = time.tv_sec * 1000 + time.tv_usec / 1000;
	pthread_mutex_unlock(&phi->dt->death);
	pthread_mutex_lock(&phi->dt->print);
	last_meal = phi->last_meal - phi->dt->initial_time;
	printf("%ld %d is eating\n", last_meal, phi->id);
	pthread_mutex_unlock(&phi->dt->print);
	usleep(phi->dt->time_to_eat * 1000);
	pthread_mutex_unlock(&phi->dt->forks[phi->id]);
	pthread_mutex_unlock(&phi->dt->forks[(phi->id + 1) % phi->dt->nb]);
}

void	thinking(t_philo *phi)
{
	long	actual_time;

	pthread_mutex_lock(&phi->dt->print);
	actual_time = get_time(phi);
	printf("%ld %d is thinking\n", actual_time, phi->id);
	pthread_mutex_unlock(&phi->dt->print);
}

void	sleeping(t_philo *phi)
{
	long	actual_time;

	pthread_mutex_lock(&phi->dt->print);
	actual_time = get_time(phi);
	printf("%ld %d is sleeping\n", actual_time, phi->id);
	pthread_mutex_unlock(&phi->dt->print);
	usleep(phi->dt->time_to_sleep * 1000);
}
