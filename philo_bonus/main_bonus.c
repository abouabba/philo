/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 05:07:20 by abouabba          #+#    #+#             */
/*   Updated: 2025/07/07 16:26:47 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	smart_sleep(long long time, t_rules *rules)
{
	long long	start;

	(void)rules;
	start = g_time();
	while (g_time() - start <= time)
		usleep(200);
}

void	kill_all_philos(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philos)
	{
		kill(rules->pids[i], SIGKILL);
		i++;
	}
}

int	start_simulation(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->nb_philos)
	{
		rules->pids[i] = fork();
		if (rules->pids[i] < 0)
		{
			while (--i >= 0)
				kill(rules->pids[i], SIGILL);
			return (1);
		}
		if (rules->pids[i] == 0)
		{
			rules->philos[i].last_meal_time = g_time();
			philosopher_routine(&rules->philos[i]);
			exit(0);
		}
		i++;
	}
	return (0);
}

void	wait_for_termination(t_rules *rules)
{
	int	status;
	int	eating;
	int	i;

	(1) && (eating = 0, i = 0);
	while (i < rules->nb_philos)
	{
		waitpid(-1, &status, 0);
		if (WIFEXITED(status))
		{
			if (WEXITSTATUS(status) == 1)
			{
				kill_all_philos(rules);
				break ;
			}
			else if (WEXITSTATUS(status) == 0)
				eating++;
		}
		i++;
		if (eating == rules->nb_philos)
		{
			cleanup(rules);
			exit(0);
		}
	}
}

int	main(int argc, char **argv)
{
	t_rules	rules;

	if (init_all(argc, argv, &rules) != 0)
		return (1);
	rules.s_tm = g_time();
	if (start_simulation(&rules) != 0)
		return (1);
	wait_for_termination(&rules);
	cleanup(&rules);
	return (0);
}
