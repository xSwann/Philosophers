/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 16:22:37 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/03 17:58:29 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

void	launch_thread(t_philo *philo, pthread_t **tab)
{
	int	result;

	result = pthread_create(&((*tab)[philo->id]), NULL, routine, philo);
	if (result != 0)
		printf("pthread_create failed)\n");
}

void	launch_monitoring(t_philo *philo, pthread_t *monitor)
{
	int	result;

	result = pthread_create(monitor, NULL, monitoring, philo);
	if (result != 0)
		printf("pthread_create failed for monitoring (error %d)\n", result);
}

void	join_monitor(pthread_t *monitor)
{
	int	result;

	result = pthread_join(*monitor, NULL);
	if (result != 0)
		printf("pthread_join failed for monitor (error %d)\n", result);
}

void	join_thread(pthread_t *tab, int id)
{
	int	result;

	result = pthread_join(tab[id], NULL);
	if (result != 0)
		printf("pthread_join failed\n");
}
