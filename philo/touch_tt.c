// #include "philo.h"

// int	all_philos_ate_enough(t_rules *rules)
// {
// 	int		i;
// 	bool	done;

// 	if (rules->nb_meals == -1)
// 		return (0);
// 	done = false;
// 	i = 0;
// 	while (i < rules->nb_philos)
// 	{
// 		pthread_mutex_lock(&rules->philos[i].meal_lock);
// 		if (rules->philos[i].meals_eaten == rules->nb_meals)
// 			done = true;
// 		pthread_mutex_unlock(&rules->philos[i].meal_lock);
// 		i++;
// 	}
// 	return (done);
// }

// int	has_someone_died(t_rules *rules)
// {
// 	int	died;

// 	pthread_mutex_lock(&rules->died_lock);
// 	died = rules->someone_died;
// 	pthread_mutex_unlock(&rules->died_lock);
// 	return (died);
// }

// void	*monitor_philosophers(t_rules *rules)
// {
// 	int			i;
// 	long long	meal_diff;

// 	while (!has_someone_died(rules))
// 	{
// 		i = 0;
// 		while (i < rules->nb_philos && !has_someone_died(rules))
// 		{
// 			pthread_mutex_lock(&rules->philos[i].meal_lock);
// 			meal_diff = get_time() - rules->philos[i].last_meal_time;
// 			pthread_mutex_unlock(&rules->philos[i].meal_lock);
// 			if (meal_diff >= rules->time_to_die)
// 			{
// 				pthread_mutex_lock(&rules->died_lock);
// 				rules->someone_died = 1;
// 				pthread_mutex_unlock(&rules->died_lock);
// 				pthread_mutex_lock(&rules->write_lock);
// 				printf("%lld %d died\n", get_time() - rules->start_time, rules->philos[i].id);
// 				pthread_mutex_unlock(&rules->write_lock);
// 				return (NULL);
// 			}
// 			i++;
// 			if (rules->philos[i].done)
// 				return (NULL) ;	
// 		}
// 		usleep(500);
// 	}
// 	return (NULL);
// }



// void	smart_sleep(long long duration, t_rules *rules)
// {
// 	long long	start;

// 	start = get_time();
// 	while (get_time() - start < duration)
// 	{
// 		pthread_mutex_lock(&rules->died_lock);
// 		if (rules->someone_died)
// 		{
// 			pthread_mutex_unlock(&rules->died_lock);
// 			break ;
// 		}
// 		pthread_mutex_unlock(&rules->died_lock);
// 		usleep(100);
// 	}
// }

// void	handle_forks(t_philosopher *philo)
// {
// 	if (philo->id % 2 == 0)
// 	{
// 		pthread_mutex_lock(philo->right_fork);
// 		print_action(philo, "has taken a fork");
// 		pthread_mutex_lock(philo->left_fork);
// 		print_action(philo, "has taken a fork");
// 	}
// 	else
// 	{
// 		pthread_mutex_lock(philo->left_fork);
// 		print_action(philo, "has taken a fork");
// 		pthread_mutex_lock(philo->right_fork);
// 		print_action(philo, "has taken a fork");
// 	}
// }

// int	one_philo(t_philosopher *philo)
// {
// 	if (philo->rules->nb_philos == 1)
// 	{
// 		print_action(philo, "has taken a fork");
// 		return (1);
// 	}
// 	return (0);
// }

// void	update_meal_time(t_philosopher *philo)
// {
// 	long long	now;

// 	now = get_time();
// 	pthread_mutex_lock(&philo->meal_lock);
// 	philo->last_meal_time = now;
// 	pthread_mutex_unlock(&philo->meal_lock);
// }

// void	is_eat(t_philosopher *philo)
// {
// 	pthread_mutex_lock(&philo->meal_lock);
// 	philo->meals_eaten++;
// 	if (philo->meals_eaten == philo->rules->nb_meals)
// 		philo->done = true;
// 	pthread_mutex_unlock(&philo->meal_lock);
// 	print_action(philo, "is eating");
// 	smart_sleep(philo->rules->time_to_eat, philo->rules);
// }

// void	is_sleeping(t_philosopher *philo)
// {
// 	print_action(philo, "is sleeping");
// 	smart_sleep(philo->rules->time_to_sleep, philo->rules);
// 	pthread_mutex_unlock(philo->right_fork);
// 	pthread_mutex_unlock(philo->left_fork);
// }

// void    *philosopher_routine(void *arg)
// {
// 	t_philosopher	*philo;

// 	if (!arg)
// 		return (NULL);
// 	philo = (t_philosopher *)arg;
// 	if (philo->id % 2 == 0)
// 		usleep(1000);
// 	while (!has_someone_died(philo->rules))
// 	{
// 		if (one_philo(philo))
// 			return (NULL);
// 		if (philo->done)
// 			break ;
// 		handle_forks(philo);
// 		is_eat(philo);
// 		update_meal_time(philo);
// 		is_sleeping(philo);
// 		print_action(philo, "is thinking");
// 	}
// 	return (NULL);
// }
