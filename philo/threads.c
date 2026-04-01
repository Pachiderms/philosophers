/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tzizi <tzizi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 23:37:01 by tzizi             #+#    #+#             */
/*   Updated: 2025/02/07 23:41:37 by tzizi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*routine_one(void *philo_p)
{
	t_philo	*philo;

	philo = (t_philo *)philo_p;
	pthread_mutex_lock(philo->lfork);
	write_status(philo, "has taken a fork");
	pthread_mutex_unlock(philo->lfork);
	ft_usleep(philo->time_to_die, philo);
	write_status(philo, "died");
	return (philo_p);
}

void	eat_action(t_philo *philo)
{
	if (philo->id % 2)
	{
		pthread_mutex_lock(philo->lfork);
		write_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->rfork);
		write_status(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->rfork);
		write_status(philo, "has taken a fork");
		pthread_mutex_lock(philo->lfork);
		write_status(philo, "has taken a fork");
	}
	philo->is_eating = 1;
	pthread_mutex_lock(philo->check_eat);
	philo->last_time_eat = actual_time();
	philo->eaten++;
	pthread_mutex_unlock(philo->check_eat);
	write_status(philo, "is eating");
	philo->is_eating = 0;
	ft_usleep(philo->time_to_eat, philo);
	pthread_mutex_unlock(philo->rfork);
	pthread_mutex_unlock(philo->lfork);
}

void	*routine(void *philo_p)
{
	t_philo	*philo;
	size_t	t_to_think;

	philo = (t_philo *)philo_p;
	if (philo->id % 2 == 0)
		ft_usleep(15, philo);
	while (check_death(philo) == 0)
	{
		eat_action(philo);
		if (check_finish(philo) == 1)
			break ;
		write_status(philo, "is sleeping");
		ft_usleep(philo->time_to_sleep, philo);
		write_status(philo, "is thinking");
		t_to_think = philo->time_to_die - philo->last_time_eat
			- philo->time_to_eat / 2;
		if (t_to_think <= 0)
			t_to_think = 0;
		else if (t_to_think > 600)
			t_to_think = 200;
		usleep(t_to_think);
	}
	return (philo_p);
}

void	create_one_thread(t_table *table, pthread_mutex_t *philo_forks)
{
	int	i;

	i = 0;
	table->philo[i].start_time = actual_time();
	table->philo[i].last_time_eat = actual_time();
	if (pthread_create(&table->philo[i].thread, NULL, &routine_one
			, &table->philo[i]) != 0)
		destroy_and_free(table, philo_forks);
	if (pthread_join(table->philo[i].thread, NULL) != 0)
		destroy_and_free(table, philo_forks);
	return ;
}

void	create_threads(t_table *table, pthread_mutex_t *philo_forks)
{
	int	i;

	i = 0;
	while (i < table->philo[0].philo_nb)
	{
		table->philo[i].start_time = actual_time();
		table->philo[i].last_time_eat = actual_time();
		if (pthread_create(&table->philo[i].thread, NULL, &routine
				, &table->philo[i]) != 0)
			destroy_and_free(table, philo_forks);
		i++;
	}
	mega_check(table->philo);
	i = 0;
	while (i < table->philo[0].philo_nb)
	{
		if (pthread_join(table->philo[i].thread, NULL) != 0)
			destroy_and_free(table, philo_forks);
		i++;
	}
	return ;
}
