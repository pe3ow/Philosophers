/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 04:33:41 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/14 03:53:12 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*routine(void *arg)
{
	t_p		*p;

	p = (t_p *)arg;
	if (p->data->num_philos == 1)
	{
		print_action(p, "has taken a fork");
		usleep(p->data->time_to_die);
		return (NULL);
	}
	if (p->id % 2 == 0)
		usleep(100);
	while (!p->data->someone_died)
	{
		print_action(p, "is thinking");
		if (p->id % 2 == 0)
			take_forks_even(p);
		else
			take_forks_odd(p);
		p->last_meal = get_time_in_ms();
		print_action(p, "is eating");
		usleep(p->data->time_to_eat * 1000);
		p->meals_eaten++;
		pthread_mutex_unlock(p->left_fork);
		pthread_mutex_unlock(p->right_fork);
		print_action(p, "is sleeping");
		usleep(p->data->time_to_sleep * 1000);
	}
	return (NULL);
}

int	main(int ac, char **av)
{
	t_p		*p;
	t_data	*data;

	data = malloc(sizeof(t_data) * ft_atoi(av[1]));
	p = malloc(sizeof(t_p) * ft_atoi(av[1]));
	if (!data || !p)
		clean_exit(p, data, 1);
	p->data = data;
	parse_args(ac, av, p, data);
	clean_exit(p, data, 0);
}
