/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 07:07:03 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/30 17:28:39 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	cleanup_2(t_rules *rules)
{
	if (rules->forks)
		sem_close(rules->forks);
	if (rules->print)
		sem_close(rules->print);
	if (rules->meal_check)
		sem_close(rules->meal_check);
	if (rules->died_check)
		sem_close(rules->died_check);
	sem_unlink("/forks");
	sem_unlink("/print");
	sem_unlink("/meal_check");
	sem_unlink("/died_check");
}

void	cleanup(t_rules *rules)
{
	int	i;

	if (!rules)
		return ;
	if (rules->philos)
		free(rules->philos);
	if (rules->pids)
	{
		i = 0;
		while (i < rules->nb_philos)
		{
			kill(rules->pids[i], SIGKILL);
			i++;
		}
		free(rules->pids);
	}
	cleanup_2(rules);
}

void	cleanup_child(t_rules *rules)
{
	if (!rules)
		return ;
	if (rules->philos)
		free(rules->philos);
	if (rules->pids)
		free(rules->pids);
	cleanup_2(rules);
}
