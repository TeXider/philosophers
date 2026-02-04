/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 22:25:54 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 10:40:33 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	philo_sleep(t_philosopher *philosopher)
{
	print_state(philosopher, SLEEPING);
	usleep(philosopher->env->time_to_sleep);
}

static void	philo_think(t_philosopher *philosopher)
{
	print_state(philosopher, THINKING);
}

static void	philo_eat(t_philosopher *philosopher)
{
	take_fork(philosopher);
	print_state(philosopher, TOOK_FORK);
	take_fork(philosopher->neighbour);
	print_state(philosopher, TOOK_FORK);
	print_state(philosopher, EATING);
	if (!is_end_of_simulation(philosopher->env))
	{
		usleep(philosopher->env->time_to_eat);
		MLOCK(&philosopher->last_meal_timestamp_mutex);
		philosopher->last_meal_timestamp = get_curr_timestamp();
		MUNLOCK(&philosopher->last_meal_timestamp_mutex);
		philosopher->meals_count++;
	}
	return_fork(philosopher->neighbour);
	return_fork(philosopher);
}

static void	wait_for_start(t_env *env)
{
	MLOCK(&env->start_mutex);
	MUNLOCK(&env->start_mutex);
}

void	*philosophy(void *void_philosopher)
{
	t_philosopher	*philosopher;

	philosopher = void_philosopher;
	wait_for_start(philosopher->env);
	if (!(philosopher->id % 2))
		wait_fork_taken(philosopher);
	else if (philosopher->id == philosopher->env->philo_count)
		wait_fork_taken(philosopher->neighbour);
	while (!is_end_of_simulation(philosopher->env))
	{
		philo_think(philosopher);
		if (is_end_of_simulation(philosopher->env))
			return (NULL);
		philo_eat(philosopher);
		if (is_end_of_simulation(philosopher->env))
			return (NULL);
		philo_sleep(philosopher);
	}
	return (NULL);
}
