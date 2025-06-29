/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 04:54:42 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/29 05:21:45 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	parse_args(int ac, char **av, t_rules *rules)
{
	if (ac != 5 && ac != 6)
		return (1);
	rules->nb_philos = ft_atoi(av[1]);
	rules->time_to_die = ft_atoi(av[2]);
	rules->time_to_eat = ft_atoi(av[3]);
	rules->time_to_sleep = ft_atoi(av[4]);
	if (ac == 6)
		rules->nb_meals = ft_atoi(av[5]);
	else
		rules->nb_meals = -1;
	rules->semone_died = 0;
	if (rules->nb_philos <= 0 || rules->time_to_die <= 0 || \
rules->time_to_eat <= 0 || rules->time_to_sleep <= 0
		|| rules->nb_meals == 0)
		return (1);
	return (0);
}

int	init_semaphores(t_rules *rules)
{
	sem_unlink("/forks");
	sem_unlink("/print");
	sem_unlink("/meal_check");
	sem_unlink("/died_check");
	rules->forks = sem_open("/forks", O_CREAT, 0644, rules->nb_philos);
	rules->print = sem_open("/print", O_CREAT, 0644, 1);
	rules->meal_check = sem_open("/meal_check", O_CREAT, 0644, 1);
	rules->died_check = sem_open("/died_check", O_CREAT, 0644, 1);
	if (rules->forks == SEM_FAILED || rules->print == SEM_FAILED || \
rules->meal_check == SEM_FAILED || rules->print == SEM_FAILED)
		return (1);
	return (0);
}

void	init_philosophers(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philos)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].meals_eaten = 0;
		rules->philos[i].last_meal_time = 0;
		rules->philos[i].rules = rules;
		i++;
	}
}

int	init_all(int ac, char **av, t_rules *rules)
{
	if (parse_args(ac, av, rules))
	{
		printf("Error: Invalid arguments\n");
		return (1);
	}
	rules->philos = malloc(sizeof(t_philosopher) * rules->nb_philos);
	rules->pids = malloc(sizeof(pid_t) * rules->nb_philos);
	if (!rules->philos || !rules->pids)
		return (1);
	if (init_semaphores(rules))
	{
		printf("Error: Faild to init semaphores\n");
		return (1);
	}
	init_philosophers(rules);
	return (0);
}
