/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 05:00:07 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/28 20:54:34 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <semaphore.h>
# include <pthread.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <signal.h>

struct s_rules;

typedef struct s_philosopher {
	int					id;
	int					meals_eaten;
	long long			last_meal_time;
	pid_t				pid;
	struct s_rules		*rules;
} t_philosopher;

typedef struct s_rules {
	int				nb_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				nb_meals;
	long long		start_time;
	sem_t			*forks;
	sem_t			*print;
	sem_t			*meal_check;
	sem_t			*meals_sem;
	pid_t			*pids;
	t_philosopher	*philos;
} t_rules;

int	ft_atoi(const char	*str);
long long	get_time(void);
void		smart_sleep(long long time, t_rules *rules);

int         init_all(int argc, char **argv, t_rules *rules);
int         parse_args(int argc, char **argv, t_rules *rules);
int         init_semaphores(t_rules *rules);
void        init_philosophers(t_rules *rules);
void        cleanup(t_rules *rules);

void        philosopher_routine(t_philosopher *philo);
void        eat(t_philosopher *philo);
void        print_action(t_philosopher *philo, char *msg);

void        *monitor(void *arg);


void        kill_all_philos(t_rules *rules);

#endif
