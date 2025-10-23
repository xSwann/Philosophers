/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 14:03:39 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/03 17:51:16 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

void	init_philo(t_philo *new_philo, t_data *dt, int i)
{
	struct timeval	time;

	new_philo->id = i;
	new_philo->meals_eaten = 0;
	new_philo->is_dead = 0;
	new_philo->dt = dt;
	new_philo->next = NULL;
	gettimeofday(&time, NULL);
	new_philo->last_meal = time.tv_sec * 1000 + time.tv_usec / 1000;
	pthread_mutex_init(&new_philo->meals_eaten_mutex, NULL);
}

void	threads_launcher(t_philo **head, pthread_t **threads, t_data *dt)
{
	t_philo			*new_philo;
	int				i;
	t_philo			*current;

	i = 0;
	*threads = malloc(sizeof(pthread_t) * dt->nb);
	while (i < dt->nb)
	{
		new_philo = malloc(sizeof(t_philo));
		if (!new_philo)
			exit(EXIT_FAILURE);
		init_philo(new_philo, dt, i);
		if (!(*head))
		{
			*head = new_philo;
			current = new_philo;
		}
		else
		{
			current->next = new_philo;
			current = new_philo;
		}
		launch_thread(new_philo, threads);
		i++;
	}
}

void	clean_exit(pthread_t *th, t_data *dt, pthread_t monitor, t_philo *head)
{
	int		i;
	t_philo	*freer;

	freer = NULL;
	i = 0;
	while (i < dt->nb)
	{
		join_thread(th, i);
		i++;
	}
	join_monitor(&monitor);
	while (head)
	{
		freer = head;
		head = head->next;
		free(freer);
		freer = NULL;
	}
	free(th);
	free(dt->forks);
	free(dt);
}

int	main(int argc, char **argv)
{
	t_data			*dt;
	pthread_t		*threads;
	pthread_t		monitor;
	t_philo			*head;

	threads = NULL;
	head = NULL;
	if (args_error_handler(argc, argv) == 1)
		return (0);
	dt = malloc(sizeof(t_data));
	init(dt, argv, argc);
	if (dt->nb == 1)
	{
		printf("%d 0 died", 0);
		return (0);
	}
	threads_launcher(&head, &threads, dt);
	launch_monitoring(head, &monitor);
	clean_exit(threads, dt, monitor, head);
	return (0);
}
