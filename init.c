/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 04:02:21 by abouabba          #+#    #+#             */
/*   Updated: 2025/05/18 06:06:55 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void init_philosophers(t_rules *rules)
{
    int i;

    if (!rules || !rules->philos || !rules->forks) // Check for NULL pointers
        return;

    i = 0;
    while (i < rules->nb_philos) // Correct loop condition
    {
        rules->philos[i].id = i + 1;
        rules->philos[i].meals_eaten = 0;
        rules->philos[i].last_meal_time = 0;
        rules->philos[i].rules = rules;
        rules->philos[i].left_fork = &rules->forks[i];
        if (i + 1 == rules->nb_philos)
            rules->philos[i].right_fork = &rules->forks[0];
        else
            rules->philos[i].right_fork = &rules->forks[i + 1];
        i++;
    }
}

int	init_mutexes(t_rules *rules)
{
	int i;

	i = 0;
	while (i < rules->nb_philos)
	{
		if (pthread_mutex_init(&rules->forks[i], NULL) != 0)
			return (1);
		i++;
	}
	if (pthread_mutex_init(&rules->write_lock, NULL) != 0)
		return (1);
	return (0);
}

int allocate_resources(t_rules *rules)
{
    if (!rules) // Check for NULL pointer
        return (1);

    rules->forks = malloc(sizeof(pthread_mutex_t) * rules->nb_philos);
    if (!rules->forks)
        return (1);

    rules->philos = malloc(sizeof(t_philosopher) * rules->nb_philos);
    if (!rules->philos)
    {
        free(rules->forks); // Free previously allocated memory
        return (1);
    }
    return (0);
}

int parse_args(int ac, char **av, t_rules *rules)
{
    if (!av || !rules) // Check for NULL pointers
        return (1);

    if (ac != 5 && ac != 6)
        return (1);

    if (!is_valid_number(av[1]) || !is_valid_number(av[2]) ||
        !is_valid_number(av[3]) || !is_valid_number(av[4]) ||
        (ac == 6 && !is_valid_number(av[5])))
        return (1);

    rules->nb_philos = ft_atoi(av[1]);
    rules->time_to_die = ft_atoi(av[2]);
    rules->time_to_eat = ft_atoi(av[3]);
    rules->time_to_sleep = ft_atoi(av[4]);

    if (ac == 6)
        rules->nb_meals = ft_atoi(av[5]);
    else
        rules->nb_meals = -1;

    if (rules->nb_philos <= 0 || rules->time_to_die <= 0 ||
        rules->time_to_eat <= 0 || rules->time_to_sleep <= 0)
        return (1);

    rules->someone_died = 0;
    return (0);
}

int init_all(int ac, char **av, t_rules *rules)
{
    if (parse_args(ac, av, rules))
    {
        printf("Error: Invalid arguments\n");
        return (1);
    }
    if (allocate_resources(rules))
    {
        printf("Error: Memory allocation failed\n");
        return (1);
    }
    if (init_mutexes(rules))
    {
        printf("Error: Mutex initialization failed\n");
        free(rules->forks);
        free(rules->philos);
        return (1);
    }
    init_philosophers(rules);
    return (0);
}
