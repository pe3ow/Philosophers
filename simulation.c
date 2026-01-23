/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:39:19 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/23 13:39:19 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	start_simulation(t_rules *rules)
{
	int			i;
	pthread_t	monitor_thread;

	rules->start_time = get_time();
	i = 0;
	while (i < rules->nb_philo)
	{
		rules->philos[i].last_meal = rules->start_time;
		if (pthread_create(&rules->philos[i].thread,
				NULL, philo_routine,
				&rules->philos[i]))
			return (1);
		i++;
	}
	if (pthread_create(&monitor_thread, NULL,
			monitor, rules))
		return (1);
	i = 0;
	while (i < rules->nb_philo)
	{
		pthread_join(rules->philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor_thread, NULL);
	return (0);
}
