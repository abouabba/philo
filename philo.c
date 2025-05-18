/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 05:57:46 by abouabba          #+#    #+#             */
/*   Updated: 2025/05/18 06:09:59 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long get_time(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}

void print_action(t_philosopher *philo, char *action)
{
    pthread_mutex_lock(&philo->rules->write_lock);
    if (!philo->rules->someone_died)
        printf("%lld %d %s\n", get_time() - philo->rules->start_time, philo->id, action);
    pthread_mutex_unlock(&philo->rules->write_lock);
}

void monitor_philosophers(t_rules *rules)
{
    int i;

    while (!rules->someone_died)
    {
        i = 0;
        while (i < rules->nb_philos)
        {
            pthread_mutex_lock(&rules->write_lock);
            if (!rules->someone_died && get_time() - rules->philos[i].last_meal_time > rules->time_to_die)
            {
                rules->someone_died = 1;
                printf("%lld %d died\n", get_time() - rules->start_time, rules->philos[i].id);
            }
            pthread_mutex_unlock(&rules->write_lock);
            i++;
        }
        usleep(1000);
    }
}

void cleanup(t_rules *rules)
{
    int i;

    if (!rules || !rules->forks || !rules->philos) // Check for NULL pointers
        return;

    i = 0;
    while (i < rules->nb_philos)
    {
        pthread_mutex_destroy(&rules->forks[i]);
        i++;
    }
    pthread_mutex_destroy(&rules->write_lock);
    free(rules->forks);
    free(rules->philos);
}

int main(int argc, char **argv)
{
    t_rules rules;
    int i;

    if (init_all(argc, argv, &rules))
        return (1);

    rules.start_time = get_time();
    i = 0;
    while (i < rules.nb_philos)
    {
        rules.philos[i].last_meal_time = rules.start_time;
        if (pthread_create(&rules.philos[i].thread, NULL, philosopher_routine, &rules.philos[i]) != 0)
        {
            printf("Error: Failed to create thread for philosopher %d\n", i + 1);
            rules.someone_died = 1; // Signal to stop the simulation
            break;
        }
        i++;
    }
    monitor_philosophers(&rules);
    while (i-- > 0) // Join only successfully created threads
        pthread_join(rules.philos[i].thread, NULL);

    cleanup(&rules);
    return (0);
}
