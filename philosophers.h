/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lbardet- <lbardet-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 03:09:41 by lbardet-          #+#    #+#             */
/*   Updated: 2026/01/20 09:09:55 by lbardet-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include "Libft/libft.h"
# include "ft_printf/ft_printf.h"
# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_p
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	long			last_meal_time;
	int				meals_eaten;
	int				last_meal;
	struct s_data	*data;
}				t_p;

typedef struct s_data
{
	int				num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	int				someone_died;
}	t_data;

void	*routine(void *arg);
void	parse_args(int ac, char **av, t_p *p, t_data *data);
void	init_value(t_p *p, t_data *data);
void	clean_exit(t_p *p, t_data *data, int code);
long	get_time_in_ms(void);
long	get_timestamp(t_p *p);
void	print_action(t_p *p, char *action);
void	destroy_mutexes(t_p *p, pthread_mutex_t *forks);
void	wait_threads(t_p *p, pthread_t monitor);
void	*monitor_routine(void *arg);
void	take_forks_even(t_p *philo);
void	take_forks_odd(t_p *philo);
void	*one_philo(void *arg);
void	ft_usleep(long time_ms, t_data *data);
void	start_threads(t_p *p, t_data *data, pthread_t *monitor);
void	init_philos(t_p *p, t_data *data);

#endif