/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 04:03:14 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/02 20:52:29 by abouabba         ###   ########.fr       */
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
		if (rules->philos[i].meals_eaten < rules->nb_meals)
			done = 0;
		i++;
	}
	return (done);
}

void	monitor_philosophers(t_rules *rules)
{
	int	i;

	while (!rules->someone_died)
	{
		i = 0;
		while (i < rules->nb_philos && !rules->someone_died)
		{
			if (get_time() - rules->philos[i].last_meal_time > rules->time_to_die)
			{
				pthread_mutex_lock(&rules->write_lock);
				rules->someone_died = 1;
				pthread_mutex_unlock(&rules->write_lock);
				pthread_mutex_lock(&rules->write_lock);
				printf("%lld %d died\n", get_time() - rules->start_time, rules->philos[i].id);
				pthread_mutex_unlock(&rules->write_lock);
				break ;
			}
			// pthread_mutex_unlock(&rules->died);
			i++;
		}
		if (!rules->someone_died && all_philos_ate_enough(rules))
		{
			pthread_mutex_lock(&rules->write_lock);
			rules->someone_died = 1;
			pthread_mutex_unlock(&rules->write_lock);
			break ;
		}
		usleep(500);
	}
}
