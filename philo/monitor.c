/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 04:03:14 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/29 02:52:20 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	destroy_inited(t_rules *rules)
{
	int	i;

	if (pthread_mutex_init(&rules->died_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&rules->write_lock);
		i = 0;
		while (i < rules->nb_philos)
			pthread_mutex_destroy(&rules->forks[i++]);
		return (1);
	}
	if (pthread_mutex_init(&rules->philos->meal_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&rules->died_lock);
		pthread_mutex_destroy(&rules->write_lock);
		i = 0;
		while (i < rules->nb_philos)
			pthread_mutex_destroy(&rules->forks[i++]);
		return (1);
	}
	return (0);
}

int	all_philos_ate_enough(t_rules *rules)
{
	int	i;

	if (rules->nb_meals == -1)
		return (0);
	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->philos[i].meal_lock);
		if (rules->philos[i].meals_eaten < rules->nb_meals)
			return (pthread_mutex_unlock(&rules->philos[i].meal_lock), 0);
		pthread_mutex_unlock(&rules->philos[i].meal_lock);
		i++;
	}
	return (1);
}

int	has_someone_died(t_rules *rules)
{
	int	died;

	pthread_mutex_lock(&rules->died_lock);
	died = rules->someone_died;
	pthread_mutex_unlock(&rules->died_lock);
	return (died);
}

int	monitor_2(t_rules *rules)
{
	int			i;
	long long	meal_diff;

	i = 0;
	while (i < rules->nb_philos && !has_someone_died(rules))
	{
		pthread_mutex_lock(&rules->philos[i].meal_lock);
		meal_diff = get_time() - rules->philos[i].last_meal_time;
		pthread_mutex_unlock(&rules->philos[i].meal_lock);
		if (meal_diff >= rules->time_to_die && !has_someone_died(rules))
		{
			pthread_mutex_lock(&rules->died_lock);
			rules->someone_died = 1;
			pthread_mutex_unlock(&rules->died_lock);
			pthread_mutex_lock(&rules->write_lock);
			printf("%lld %d died\n", get_time() - rules->start_time \
, rules->philos[i].id);
			pthread_mutex_unlock(&rules->write_lock);
			return (1);
		}
		i++;
	}
	return (0);
}

void	monitor_philosophers(t_rules *rules)
{
	while (!has_someone_died(rules))
	{
		if (monitor_2(rules))
			return ;
		if (all_philos_ate_enough(rules))
		{
			pthread_mutex_lock(&rules->died_lock);
			rules->someone_died = 1;
			pthread_mutex_unlock(&rules->died_lock);
			return ;
		}
	}
}
