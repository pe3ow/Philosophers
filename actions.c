/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:35:55 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/23 13:35:55 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	eat(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->id % 2 == 0)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	else
	{
		first = philo->left_fork;
		second = philo->right_fork;
	}
	pthread_mutex_lock(first);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(second);
	print_action(philo, "has taken a fork");
	pthread_mutex_lock(&philo->rules->death);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->rules->death);
	print_action(philo, "is eating");
	usleep(philo->rules->time_eat * 1000);
	philo->meals_eaten++;
	pthread_mutex_unlock(first);
	pthread_mutex_unlock(second);
}

static int	check_dead(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->death);
	if (philo->rules->someone_dead)
	{
		pthread_mutex_unlock(&philo->rules->death);
		return (1);
	}
	pthread_mutex_unlock(&philo->rules->death);
	return (0);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		if (check_dead(philo))
			break ;
		eat(philo);
		if (check_dead(philo))
			break ;
		print_action(philo, "is sleeping");
		usleep(philo->rules->time_sleep * 1000);
		print_action(philo, "is thinking");
	}
	return (NULL);
}
