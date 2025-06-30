/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 17:41:52 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/29 15:21:18 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdbool.h>

typedef struct s_philosopher {
	int					id;
	int					meals_eaten;
	long long			last_meal_time;
	pthread_t			thread;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	pthread_mutex_t		meal_lock;
	struct s_rules		*rules;
}						t_philosopher;

typedef struct s_rules {
	int					nb_philos;
	int					time_to_die;
	int					time_to_eat;
	int					time_to_sleep;
	int					nb_meals;
	long long			start_time;
	int					someone_died;
	pthread_mutex_t		*forks;
	pthread_mutex_t		write_lock;
	pthread_mutex_t		died_lock;
	t_philosopher		*philos;
}						t_rules;

int			ft_isdigit(int c);
int			ft_atoi(const char *str);
int			is_valid_number(char *str);
long long	get_time(void);
void		print_action(t_philosopher *philo, char *action);
int			parse_args(int ac, char **av, t_rules *rules);
int			allocate_resources(t_rules *rules);
int			init_mutexes(t_rules *rules);
void		init_philosophers(t_rules *rules);
int			init_all(int ac, char **av, t_rules *rules);
void		*philosopher_routine(void *arg);
void		monitor_philosophers(t_rules *rules);
int			all_philos_ate_enough(t_rules *rules);
void		cleanup(t_rules *rules);
int			has_someone_died(t_rules *rules);
int			destroy_inited(t_rules *rules);

#endif