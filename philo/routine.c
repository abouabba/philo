/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 06:21:32 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/18 15:30:37 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	smart_sleep(long long duration, t_rules *rules)
{
	long long	start;

	start = get_time();
	while (get_time() - start <= duration)
	{
		pthread_mutex_lock(&rules->died_lock);
		if (rules->someone_died)
		{
			pthread_mutex_unlock(&rules->died_lock);
			break ;
		}
		pthread_mutex_unlock(&rules->died_lock);
		usleep(200);
	}
}

void	take_a_fork(t_philosopher *philo)
{
	if (has_someone_died(philo->rules))
		return ;
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, "has taken a fork");
	}
}

void	is_eating(t_philosopher *philo)
{
	if (has_someone_died(philo->rules))
		return ;
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->meal_lock);
	print_action(philo, "is eating");
	smart_sleep(philo->rules->time_to_eat, philo->rules);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_lock(&philo->meal_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_lock);
}

void	is_sleeping(t_philosopher *philo)
{
	if (has_someone_died(philo->rules))
		return ;
	print_action(philo, "is sleeping");
	smart_sleep(philo->rules->time_to_sleep, philo->rules);
}

void    *philosopher_routine(void *arg)
{
	t_philosopher	*philo;

	if (!arg)
		return (NULL);
	philo = (t_philosopher *)arg;
	if (philo->id % 2 == 0)
		usleep(philo->rules->time_to_eat);
	if (philo->rules->nb_philos == 1)
	{
		print_action(philo, "has taken a fork");
		smart_sleep(philo->rules->time_to_die + 1, philo->rules);
		return (NULL);
	}
	while (!has_someone_died(philo->rules))
	{
		take_a_fork(philo);
		is_eating(philo);
		is_sleeping(philo);
		print_action(philo, "is thinking");
	}
	return (NULL);
}
