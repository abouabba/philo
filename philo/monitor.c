/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 04:03:14 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/15 12:58:09 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_philos_ate_enough(t_rules *rules)
{
	int	i;
	int	done;

	if (rules->nb_meals == -1)
		return (0);
	done = 1;
	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_mutex_lock(&rules->philos[i].meal_lock);
		if (rules->philos[i].meals_eaten < rules->nb_meals)
			done = 0;
		pthread_mutex_unlock(&rules->philos[i].meal_lock);
		i++;
	}
	return (done);
}

void	monitor_philosophers(t_rules *rules)
{
	int			i;
	long long	meal_diff;

	while (!rules->someone_died)
	{
		i = 0;
		pthread_mutex_lock(&rules->philos->meal_lock);
		meal_diff = get_time() - rules->philos[i].last_meal_time;
		pthread_mutex_unlock(&rules->philos->meal_lock);
		while (i < rules->nb_philos && !rules->someone_died)
		{
			if (meal_diff > rules->time_to_die)
			{
				pthread_mutex_lock(&rules->died_lock);
				rules->someone_died = 1;
				pthread_mutex_unlock(&rules->died_lock);
				pthread_mutex_lock(&rules->write_lock);
				printf("%lld %d died\n", get_time() - rules->start_time, rules->philos[i].id);
				pthread_mutex_unlock(&rules->write_lock);
				return ;
			}
			// pthread_mutex_unlock(&rules->died);
			i++;
		}
		if (all_philos_ate_enough(rules))
			return ;
		usleep(500);
	}
}
