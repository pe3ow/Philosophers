/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 07:05:45 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/14 03:53:34 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	parse_args(int ac, char **av, t_p *p, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 1;
	if (ac != 5)
		clean_exit(p, data, 2);
	while (av[j])
	{
		while ((av[j][i] >= '0' && av[j][i] <= '9') || av[j][i])
			i++;
		if (av[j][i] != 0)
			clean_exit(p, data, 1);
		j++;
		i = 0;
	}
	p->data->num_philos = ft_atoi(av[1]);
	p->data->time_to_die = ft_atoi(av[2]);
	p->data->time_to_eat = ft_atoi(av[3]);
	p->data->time_to_sleep = ft_atoi(av[4]);
	p->data->forks = malloc(sizeof(pthread_mutex_t) * ft_atoi(av[1]));
	if (p->data->time_to_die <= 0 || p->data->time_to_eat <= 0
		|| p->data->time_to_sleep <= 0 || p->data->num_philos <= 1)
		clean_exit(p, data, 1);
	init_value(p, data);
}

void	init_value(t_p *p, t_data *data)
{
	int	i;

	i = -1;
	while (++i < p->data->num_philos)
		pthread_mutex_init(&p->data->forks[i], NULL);
	pthread_mutex_init(&p->data->print_mutex, NULL);
	i = -1;
	while (++i < data->num_philos)
	{
		p[i].id = i + 1;
		p[i].left_fork = &p->data->forks[i];
		p[i].right_fork = &p->data->forks[(i + 1) % p->data->num_philos];
		p[i].last_meal = get_time_in_ms();
		p[i].meals_eaten = 0;
		p[i].data = data;
	}
	i = -1;
	while (++i < p->data->num_philos)
		pthread_create(&p[i].thread, NULL, &routine, &p[i]);
	p->data->start_time = get_time_in_ms();
}

void	monitor_routine(t_p *p)
{
	int	i;

	while (!p->data->someone_died)
	{
		i = 0;
		while (i < p->data->num_philos)
		{
			if (get_time_in_ms() - p[i].last_meal_time > p->data->time_to_die)
			{
				print_action(&p[i], "died");
				p->data->someone_died = 1;
				return ;
			}
			i++;
		}
		usleep(1000);
	}
}

