/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 13:41:33 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/03 15:33:29 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

int	fork_handler(t_philo *phi)
{
	if (phi->id % 2 == 0)
	{
		if (lock_forks_pair(phi) == 1)
			return (1);
	}
	else
	{
		if (lock_forks_odd(phi) == 1)
			return (1);
	}
	return (0);
}

int	is_dead(t_philo *phi)
{
	int	local_stop;

	pthread_mutex_lock(&phi->dt->death);
	local_stop = phi->dt->stop;
	pthread_mutex_unlock(&phi->dt->death);
	if (local_stop)
		return (1);
	return (0);
}

int	is_full(t_philo *phi)
{
	int	local_meals;

	pthread_mutex_lock(&phi->meals_eaten_mutex);
	local_meals = phi->meals_eaten;
	pthread_mutex_unlock(&phi->meals_eaten_mutex);
	if (local_meals == phi->dt->meals_required)
		return (1);
	return (0);
}

void	*routine(void *arg)
{
	t_philo			*phi;
	struct timeval	time;

	phi = (t_philo *)arg;
	while (1)
	{
		if (is_dead(phi))
			return (NULL);
		if (fork_handler(phi) == 1)
			return (NULL);
		pthread_mutex_lock(&phi->dt->death);
		pthread_mutex_unlock(&phi->dt->death);
		eating(phi, time);
		pthread_mutex_lock(&phi->meals_eaten_mutex);
		phi->meals_eaten++;
		pthread_mutex_unlock(&phi->meals_eaten_mutex);
		if (is_dead(phi))
			return (NULL);
		thinking(phi);
		sleeping(phi);
		if (is_full(phi))
			return (NULL);
	}
}
