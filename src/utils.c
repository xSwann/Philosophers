/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: slatrech <slatrech@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 15:24:44 by slatrech          #+#    #+#             */
/*   Updated: 2025/06/04 09:31:06 by slatrech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philosopher.h"

int	ft_atoi(const char *ch)
{
	int	i;
	int	nb;
	int	signe;

	i = 0;
	nb = 0;
	signe = 1;
	while ((ch[i] >= 9 && ch[i] <= 13) || ch[i] == 32)
		i++;
	if (ch[i] == '-')
	{
		signe *= -1;
		i++;
	}
	else if (ch[i] == '+')
		i++;
	while (ch[i] >= '0' && ch[i] <= '9')
	{
		nb = (nb * 10) + (ch[i] - '0');
		i++;
	}
	return (nb * signe);
}

int	is_valid_args(char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (argv[i])
	{
		j = 0;
		if (argv[i][0] == '\0')
			return (0);
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
				return (0);
			else
				j++;
		}
		i++;
	}
	return (1);
}

long	get_time(t_philo *philo)
{
	long			a_time;
	struct timeval	time;

	gettimeofday(&time, NULL);
	a_time = time.tv_sec * 1000 + time.tv_usec / 1000 - philo->dt->initial_time;
	return (a_time);
}

int	args_error_handler(int argc, char **argv)
{
	if (argc != 6 && argc != 5)
	{
		printf("You must enter at least 4 arguments\n");
		return (1);
	}
	if (!is_valid_args(argv))
	{
		printf("Arguments must be numbers\n");
		return (1);
	}
	return (0);
}

void	print_take_fork(t_philo *phi)
{
	long	actual_time;

	pthread_mutex_lock(&phi->dt->print);
	actual_time = get_time(phi);
	printf("%ld %d has taken a fork\n", actual_time, phi->id);
	pthread_mutex_unlock(&phi->dt->print);
}
