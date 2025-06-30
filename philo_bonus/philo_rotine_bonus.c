/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_rotine_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 06:22:51 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/30 18:23:28 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	print_action(t_philosopher *philo, char *msg)
{
	sem_wait(philo->rules->print);
	printf("%lld %d %s\n", g_time() - philo->rules->s_tm, \
philo->id, msg);
	sem_post(philo->rules->print);
}

void	eat(t_philosopher *philo)
{
	sem_wait(philo->rules->died_check);
	if (philo->rules->semone_died)
	{
		sem_post(philo->rules->died_check);
		return ;
	}
	sem_post(philo->rules->died_check);
	sem_wait(philo->rules->forks);
	sem_wait(philo->rules->forks);
	print_action(philo, "has taken a fork");
	print_action(philo, "has taken a fork");
	sem_wait(philo->rules->meal_check);
	philo->ml_eat++;
	philo->last_meal_time = g_time();
	sem_post(philo->rules->meal_check);
	print_action(philo, "is eating");
	smart_sleep(philo->rules->time_to_eat, philo->rules);
	sem_post(philo->rules->forks);
	sem_post(philo->rules->forks);
}

void	*monitor(void *arg)
{
	t_philosopher	*philo;

	philo = (t_philosopher *)arg;
	while (1)
	{
		sem_wait(philo->rules->meal_check);
		if (philo->rules->nb_mls != -1 && philo->ml_eat >= philo->rules->nb_mls)
		{
			sem_wait(philo->rules->died_check);
			philo->rules->semone_died = 1;
			sem_post(philo->rules->died_check);
			sem_post(philo->rules->meal_check);
			break ;
		}
		if (g_time() - philo->last_meal_time >= philo->rules->time_to_die)
		{
			sem_wait(philo->rules->print);
			printf ("%lld %d died\n", g_time() - philo->rules->s_tm, philo->id);
			sem_post(philo->rules->meal_check);
			cleanup_child(philo->rules);
			exit(1);
		}
		sem_post(philo->rules->meal_check);
	}
	return (NULL);
}

void	create_thread(t_philosopher *philo)
{
	pthread_t	monitor_thread;

	if (pthread_create(&monitor_thread, NULL, monitor, philo) != 0)
	{
		printf("Error: creating monitor thread\n");
		cleanup_child(philo->rules);
		exit (1);
	}
	pthread_detach(monitor_thread);
}

void	philosopher_routine(t_philosopher *philo)
{
	if (philo->id % 2 == 0)
		usleep(500);
	create_thread(philo);
	while (1)
	{
		sem_wait(philo->rules->died_check);
		if (philo->rules->semone_died)
		{
			sem_post(philo->rules->died_check);
			break ;
		}
		sem_post(philo->rules->died_check);
		eat(philo);
		sem_wait(philo->rules->died_check);
		if (philo->rules->semone_died)
		{
			sem_post(philo->rules->died_check);
			break ;
		}
		sem_post(philo->rules->died_check);
		sem_wait(philo->rules->died_check);
		print_action(philo, "is sleeping");
		smart_sleep(philo->rules->time_to_sleep, philo->rules);
		print_action(philo, "is thinking");
	}
}
