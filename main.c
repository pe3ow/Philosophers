/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 13:35:51 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/23 13:35:51 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	parse_args(t_rules *rules, char **av)
{
	rules->nb_philo = ft_atoi(av[1]);
	rules->time_die = ft_atoi(av[2]);
	rules->time_eat = ft_atoi(av[3]);
	rules->time_sleep = ft_atoi(av[4]);
	rules->must_eat = -1;
	if (av[5])
		rules->must_eat = ft_atoi(av[5]);
	return (0);
}

int	main(int ac, char **av)
{
	t_rules	rules;

	if (ac < 5 || ac > 6)
		return (1);
	parse_args(&rules, av);
	if (init_all(&rules, av))
		return (1);
	start_simulation(&rules);
	free_all(&rules);
	return (0);
}
