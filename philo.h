/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leo <@student.42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 09:45:01 by lbardet-            #+#    #+#           */
/*   Updated: 2026/01/23 13:28:06 by lbardet-           ###   ########.fr     */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_rules	t_rules;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_rules			*rules;
}	t_philo;

typedef struct s_rules
{
	int				nb_philo;
	long			time_die;
	long			time_eat;
	long			time_sleep;
	int				must_eat;
	int				someone_dead;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	pthread_mutex_t	death;
	t_philo			*philos;
}	t_rules;

int		init_all(t_rules *rules, char **av);
int		start_simulation(t_rules *rules);
long	get_time(void);
void	print_action(t_philo *philo, char *str);
int		ft_atoi(const char *str);
void	*monitor(void *arg);
void	free_all(t_rules *rules);
void	*philo_routine(void *arg);

#endif
