/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:35:59 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/23 13:35:59 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_rules *rules, t_philo *philo)
{
	if (get_time() - philo->last_meal > rules->time_die)
	{
		rules->someone_dead = 1;
		pthread_mutex_lock(&rules->print);
		printf("%ld %d died\n", get_time() - rules->start_time, philo->id);
		pthread_mutex_unlock(&rules->print);
		return (1);
	}
	return (0);
}

void	*monitor(void *arg)
{
	t_rules	*rules;
	int		i;

	rules = (t_rules *)arg;
	while (1)
	{
		i = 0;
		while (i < rules->nb_philo)
		{
			pthread_mutex_lock(&rules->death);
			if (!rules->someone_dead && check_death(rules, &rules->philos[i]))
			{
				pthread_mutex_unlock(&rules->death);
				return (NULL);
			}
			pthread_mutex_unlock(&rules->death);
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}
