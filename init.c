/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:39:03 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/23 13:39:03 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_mutexes(t_rules *rules)
{
	int	i;

	rules->forks = malloc(sizeof(pthread_mutex_t)
			* rules->nb_philo);
	if (!rules->forks)
		return (1);
	i = 0;
	while (i < rules->nb_philo)
	{
		if (pthread_mutex_init(&rules->forks[i], NULL))
			return (1);
		i++;
	}
	if (pthread_mutex_init(&rules->print, NULL))
		return (1);
	if (pthread_mutex_init(&rules->death, NULL))
		return (1);
	return (0);
}

static int	init_philos(t_rules *rules)
{
	int	i;

	rules->philos = malloc(sizeof(t_philo)
			* rules->nb_philo);
	if (!rules->philos)
		return (1);
	i = 0;
	while (i < rules->nb_philo)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].meals_eaten = 0;
		rules->philos[i].last_meal = get_time();
		rules->philos[i].left_fork = &rules->forks[i];
		rules->philos[i].right_fork = &rules->forks[(i + 1) % rules->nb_philo];
		rules->philos[i].rules = rules;
		i++;
	}
	return (0);
}

int	init_all(t_rules *rules, char **av)
{
	(void)av;
	rules->someone_dead = 0;
	if (init_mutexes(rules))
		return (1);
	if (init_philos(rules))
		return (1);
	return (0);
}
