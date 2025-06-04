/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 06:21:32 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/02 22:58:43 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	smart_sleep(long long duration, t_rules *rules)
{
	long long	start;

	start = get_time();
	while (!rules->someone_died)
	{
		if (get_time() - start >= duration)
			break ;
		usleep(100);
	}
}

void    *philosopher_routine(void *arg)
{
	t_philosopher	*philo;

	if (!arg)
		return (NULL);
	philo = (t_philosopher *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	while (!philo->rules->someone_died)
	{
		if (philo->rules->nb_philos == 1)
		{
			print_action(philo, "has taken a fork");
			break ;
		}
		if (pthread_mutex_lock(philo->left_fork) != 0)
			break ;
		print_action(philo, "has taken a fork");
		if (pthread_mutex_lock(philo->right_fork) != 0)
		{
			pthread_mutex_unlock(philo->left_fork);
			break ;
		}
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(&philo->rules->write_lock);
		philo->last_meal_time = get_time();
		pthread_mutex_unlock(&philo->rules->write_lock);
		print_action(philo, "is eating");
		smart_sleep(philo->rules->time_to_eat, philo->rules);
		philo->meals_eaten++;
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		print_action(philo, "is sleeping");
		smart_sleep(philo->rules->time_to_sleep, philo->rules);
		print_action(philo, "is thinking");
	}
	return (NULL);
}
