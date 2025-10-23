/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 15:29:27 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/04 10:07:48 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

int	philo_is_dead(t_data *d, t_philo *head, t_philo *p)
{
	struct timeval	tv;
	long			now;

	pthread_mutex_lock(&d->death);
	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	if (now - p->last_meal > d->time_to_die)
	{
		d->stop = 1;
		pthread_mutex_unlock(&d->death);
		pthread_mutex_lock(&d->print);
		printf("%ld %d died\n", now - head->dt->initial_time, p->id);
		pthread_mutex_unlock(&d->print);
		return (1);
	}
	pthread_mutex_unlock(&d->death);
	return (0);
}

int	philo_is_full(t_data *d, int all_ate)
{
	if (d->meals_required > 0 && all_ate)
	{
		pthread_mutex_lock(&d->death);
		d->stop = 1;
		pthread_mutex_unlock(&d->death);
		return (1);
	}
	return (0);
}

int	pass_to_next_philo(t_philo **p, t_data *d)
{
	long	actual_meal;

	pthread_mutex_lock(&((*p)->meals_eaten_mutex));
	actual_meal = (*p)->meals_eaten;
	pthread_mutex_unlock(&(*p)->meals_eaten_mutex);
	if (d->meals_required > 0 && actual_meal >= d->meals_required)
	{
		*p = (*p)->next;
		return (1);
	}
	return (0);
}

void	check_if_all_ate(t_philo *p, t_data *d, int *all_ate)
{
	pthread_mutex_lock(&p->meals_eaten_mutex);
	if (d->meals_required > 0 && p->meals_eaten < d->meals_required)
		*all_ate = 0;
	pthread_mutex_unlock(&p->meals_eaten_mutex);
}

void	*monitoring(void *arg)
{
	t_philo	*head;
	t_philo	*p;
	t_data	*d;
	int		all_ate;

	head = (t_philo *)arg;
	d = head->dt;
	while (!d->stop)
	{
		all_ate = (d->meals_required > 0);
		p = head;
		while (p)
		{
			if (pass_to_next_philo(&p, d) == 1)
				continue ;
			if (philo_is_dead(d, head, p) == 1)
				return (NULL);
			check_if_all_ate(p, d, &all_ate);
			p = p->next;
		}
		if (philo_is_full(d, all_ate) == 1)
			return (NULL);
		usleep(50);
	}
	return (NULL);
}
