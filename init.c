/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 07:05:45 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/20 09:16:11 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	init_philos(t_p *p, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		p[i].id = i + 1;
		p[i].left_fork = &data->forks[i];
		p[i].right_fork = &data->forks[(i + 1) % data->num_philos];
		p[i].last_meal = data->start_time;
		p[i].meals_eaten = 0;
		p[i].data = data;
		i++;
	}
}

void	start_threads(t_p *p, t_data *data, pthread_t *monitor)
{
	int	i;

	if (data->num_philos == 1)
	{
		pthread_create(&p[0].thread, NULL, one_philo, &p[0]);
		return ;
	}

	i = 0;
	while (i < data->num_philos)
	{
		if (p[i].id % 2 == 0)
			ft_usleep(10, data);
		pthread_create(&p[i].thread, NULL, routine, &p[i]);
		i++;
	}

	pthread_create(monitor, NULL, monitor_routine, p);
}

void	*monitor_routine(void *arg)
{
	t_p	*p;
	int	i;

	p = (t_p *)arg;
	while (!p->data->someone_died)
	{
		i = 0;
		while (i < p->data->num_philos)
		{
			if (get_time_in_ms() - p[i].last_meal > p->data->time_to_die)
			{
				print_action(&p[i], "died");
				p->data->someone_died = 1;
				return (NULL);
			}
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}
