/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_rotine_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 06:22:51 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/27 05:23:27 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void    smart_sleep(long long time, t_rules *rules)
{
	(void)rules;
	long long   start;

	start = get_time();
	while (get_time() - start < time)
		usleep(500);
}

void    print_action(t_philosopher *philo, char *msg)
{
	sem_wait(philo->rules->print);
	printf("%lld %d %s\n", get_time() - philo->rules->start_time, philo->id, msg);
	sem_post(philo->rules->print);
}

void    eat(t_philosopher *philo)
{
	sem_wait(philo->rules->forks);
	print_action(philo, "has taken a fork");
	sem_wait(philo->rules->forks);
	print_action(philo, "has taken a fork");
	
	sem_wait(philo->rules->meal_check);
	philo->last_meal_time = get_time();
	print_action(philo, "is eating");
	sem_post(philo->rules->meal_check);

	smart_sleep(philo->rules->time_to_eat, philo->rules);
	philo->meals_eaten++;

	sem_post(philo->rules->forks);
	sem_post(philo->rules->forks);
}

void    *monitor(void *arg)
{
	t_philosopher *philo;

	philo = (t_philosopher *)arg;
	while (1)
	{
		sem_wait(philo->rules->meal_check);
		if (get_time() - philo->last_meal_time >= philo->rules->time_to_die)
		{
			print_action(philo, "died");
			sem_post(philo->rules->print);
			sem_post(philo->rules->meal_check);
			exit (1);
		}
		sem_post(philo->rules->meal_check);
		usleep(1000);
	}
	return (NULL);
}

void	philosopher_routine(t_philosopher *philo)
{
	pthread_t	monitor_thread;

	philo->last_meal_time = get_time();
	if (pthread_create(&monitor_thread, NULL, monitor, philo) != 0)
	{
		printf("Error: creating monitor thread\n");
		exit (1);
	}
	pthread_detach(monitor_thread);
	while (1)
	{
		eat(philo);
		if (philo->rules->nb_meals != -1 && philo->meals_eaten >= philo->rules->nb_meals)
			exit (0);
		print_action(philo, "is sleeping");
		smart_sleep(philo->rules->time_to_sleep, philo->rules);
		print_action(philo, "is thinking");
	}
}
