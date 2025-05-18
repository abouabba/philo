/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 06:21:32 by abouabba          #+#    #+#             */
/*   Updated: 2025/05/17 06:21:53 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void    *philosopher_routine(void *arg)
{
    t_philosopher *philo;

    if (!arg) // Check for NULL pointer
        return (NULL);

    philo = (t_philosopher *)arg;
    if (philo->id % 2 == 0)
        usleep(1000);

    while (!philo->rules->someone_died)
    {
        if (pthread_mutex_lock(philo->left_fork) != 0)
            break;
        print_action(philo, "has taken a fork");

        if (pthread_mutex_lock(philo->right_fork) != 0)
        {
            pthread_mutex_unlock(philo->left_fork);
            break;
        }
        print_action(philo, "has taken a fork");

        pthread_mutex_lock(&philo->rules->write_lock);
        philo->last_meal_time = get_time();
        pthread_mutex_unlock(&philo->rules->write_lock);

        print_action(philo, "is eating");
        usleep(philo->rules->time_to_eat * 1000);
        philo->meals_eaten++;

        pthread_mutex_unlock(philo->right_fork);
        pthread_mutex_unlock(philo->left_fork);

        print_action(philo, "is sleeping");
        usleep(philo->rules->time_to_sleep * 1000);

        print_action(philo, "is thinking");
    }
    return (NULL);
}
