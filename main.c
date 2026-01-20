/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 04:33:41 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/20 09:37:07 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*routine(void *arg)
{
	t_p	*p;

	p = (t_p *)arg;
	if (p->data->num_philos == 1)
	{
		one_philo(p);
		return (NULL);
	}
	if (p->id % 2 == 0)
		ft_usleep(10, p->data);
	while (!p->data->someone_died)
	{
		print_action(p, "is thinking");
		if (p->id % 2 == 0)
			take_forks_even(p);
		else
			take_forks_odd(p);
		pthread_mutex_lock(&p->data->print_mutex);
		p->last_meal = get_time_in_ms();
		pthread_mutex_unlock(&p->data->print_mutex);
		print_action(p, "is eating");
		ft_usleep(p->data->time_to_eat, p->data);
		p->meals_eaten++;
		pthread_mutex_unlock(p->left_fork);
		pthread_mutex_unlock(p->right_fork);
		print_action(p, "is sleeping");
		ft_usleep(p->data->time_to_sleep, p->data);
	}
	return (NULL);
}

int	main(int ac, char **av)
{
	t_data		data;
	t_p			*p;
	pthread_t	monitor;
	int			i;

	if (ac != 5)
		return (clean_exit(NULL, NULL, 2), 1);
	data.num_philos = ft_atoi(av[1]);
	data.time_to_die = ft_atoi(av[2]);
	data.time_to_eat = ft_atoi(av[3]);
	data.time_to_sleep = ft_atoi(av[4]);
	if (data.num_philos < 1 || data.time_to_die <= 0
		|| data.time_to_eat <= 0 || data.time_to_sleep <= 0)
		return (clean_exit(NULL, NULL, 2), 0);
	data.forks = malloc(sizeof(pthread_mutex_t) * data.num_philos);
	if (!data.forks)
		return (clean_exit(NULL, NULL, 1), 0);
	p = malloc(sizeof(t_p) * data.num_philos);
	if (!p)
		return (free(data.forks), write(2, "Malloc error\n", 13), 1);
	data.someone_died = 0;
	data.start_time = get_time_in_ms();
	pthread_mutex_init(&data.print_mutex, NULL);
	init_philos(p, &data);
	start_threads(p, &data, &monitor);
	pthread_join(monitor, NULL);
	i = 0;
	while (i < data.num_philos)
		pthread_join(p[i++].thread, NULL);
	clean_exit(p, &data, 0);
	return (0);
}
