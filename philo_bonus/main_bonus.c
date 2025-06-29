/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 05:07:20 by abouabba          #+#    #+#             */
/*   Updated: 2025/06/29 04:51:41 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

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
			return (1);
		if (rules->pids[i] == 0)
		{
			philosopher_routine(&rules->philos[i]);
			exit(0);
		}
		i++;
	}
	return (0);
}

// void	wait_remaining_processes(t_rules *rules)
// {
// 	int	i;

// 	i = 0;
// 	while (i < rules->nb_philos)
// 	{
// 		waitpid(rules->pids[i], NULL, 0);
// 		i++;
// 	}
// }

void	wait_for_termination(t_rules *rules)
{
	int	status;
	int	exited_philos;

	status = 0;
	exited_philos = 0;
	while (exited_philos < rules->nb_philos)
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
				exited_philos++;
		}
	}
}

int	main(int argc, char **argv)
{
	t_rules	rules;

	if (init_all(argc, argv, &rules) != 0)
		return (1);
	rules.start_time = get_time();
	if (start_simulation(&rules) != 0)
		return (1);
	wait_for_termination(&rules);
	cleanup(&rules);
	return (0);
}
