/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 06:32:44 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/14 04:02:19 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	clean_exit(t_p *p, t_data *data, int code)
{
	if (code == 1)
		ft_printf("Error: Invalid arguments\n");
	else if (code == 2)
		ft_printf("Error: Wrong number of arguments\n");
	free(p);
	free(data);
	exit(code);
}

long	get_time_in_ms(void)
{
	struct timeval	tv;
	long			time_in_ms;

	gettimeofday(&tv, NULL);
	time_in_ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (time_in_ms);
}

long	get_timestamp(t_p *p)
{
	return (get_time_in_ms() - p->data->start_time);
}

void	print_action(t_p *p, char *action)
{
	long	timestamp;

	pthread_mutex_lock(&p->data->print_mutex);
	timestamp = get_time_in_ms() - p->data->start_time;
	printf("%ld %d %s\n", timestamp, p->id, action);
	pthread_mutex_unlock(&p->data->print_mutex);
}

void	wait_threads(t_p *p, pthread_t monitor)
{
	int	i;

	i = 0;
	while (i < p[0].data->num_philos)
	{
		pthread_join(p[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
}

