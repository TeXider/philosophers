/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 22:25:54 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 21:06:02 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	philo_sleep(t_philosopher *philo)
{
	print_state(philo, SLEEPING);
	usleep(philo->env->time_to_sleep);
}

static void	philo_eat(t_philosopher *philo)
{
	take_fork(philo);
	print_state(philo, TOOK_FORK);
	take_fork(philo->neighbour);
	print_state(philo, TOOK_FORK);
	print_state(philo, EATING);
	if (!is_end_of_simulation(philo->env))
	{
		usleep(philo->env->time_to_eat);
		update_last_meal(philo);
		philo->meals_count++;
		if (!philo->has_eaten_max_meals
			&& philo->meals_count >= philo->env->max_meals)
		{
			MLOCK(&philo->env->have_eaten_max_meals_count_mutex);
			philo->env->have_eaten_max_meals_count++;
			MUNLOCK(&philo->env->have_eaten_max_meals_count_mutex);
		}
	}
	return_fork(philo->neighbour);
	return_fork(philo);
}

static void	philo_think(t_philosopher *philo)
{
	print_state(philo, THINKING);
}

void	*philosophy(void *void_philo)
{
	t_philosopher	*philo;

	philo = void_philo;
	wait_for_start(philo->env);
	if (!(philo->id % 2))
		wait_fork_taken(philo);
	else if (philo->id == philo->env->philos_count)
		wait_fork_taken(philo->neighbour);
	update_last_meal(philo);
	while (!is_end_of_simulation(philo->env))
	{
		philo_think(philo);
		if (is_end_of_simulation(philo->env))
			return (NULL);
		philo_eat(philo);
		if (is_end_of_simulation(philo->env))
			return (NULL);
		philo_sleep(philo);
	}
	return (NULL);
}
