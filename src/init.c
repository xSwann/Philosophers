/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 15:27:24 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/03 15:35:57 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

void	init(t_data *dt, char **values, int argc)
{
	int				i;
	struct timeval	time;

	i = 0;
	dt->nb = ft_atoi(values[1]);
	dt->time_to_die = ft_atoi(values[2]);
	dt->time_to_eat = ft_atoi(values[3]);
	dt->time_to_sleep = ft_atoi(values[4]);
	gettimeofday(&time, NULL);
	dt->initial_time = time.tv_sec * 1000 + time.tv_usec / 1000;
	if (argc == 6)
		dt->meals_required = ft_atoi(values[5]);
	else
		dt->meals_required = -1;
	dt->stop = 0;
	dt->forks = malloc(sizeof(pthread_mutex_t) * dt->nb);
	if (!dt->forks)
		return ;
	while (i < dt->nb)
	{
		pthread_mutex_init(&dt->forks[i], NULL);
		i++;
	}
	pthread_mutex_init(&dt->print, NULL);
	pthread_mutex_init(&dt->death, NULL);
}
