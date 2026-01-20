/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 03:49:00 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/20 09:10:05 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	take_forks_even(t_p *philo)
{
	pthread_mutex_lock(philo->right_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");
}

void	take_forks_odd(t_p *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	print_action(philo, "has taken a fork");
}

void	destroy_mutexes(t_p *p, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	while (i < p->data->num_philos)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
	pthread_mutex_destroy(&p->data->print_mutex);
}

void	*one_philo(void *arg)
{
	t_p	*philo;

	philo = (t_p *)arg;
	print_action(philo, "has taken a fork");
	ft_usleep(philo->data->time_to_die, philo->data);
	print_action(philo, "died");
	return (NULL);
}

void	ft_usleep(long time_ms, t_data *data)
{
	long	start;

	start = get_time_in_ms();
	while (!data->someone_died
		&& get_time_in_ms() - start < time_ms)
		usleep(500);
}
