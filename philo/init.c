/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:59:31 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 21:05:03 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool	init_philosopher(t_philosopher **philo, int id, t_env *env)
{
	char	mutex_init_lvl;

	*philo = malloc(sizeof(t_philosopher));
	if (!*philo)
	{
		throw_error(MALLOC_ERR);
		return (true);
	}
	mutex_init_lvl = 0;
	if (safe_mutex_init(&(*philo)->is_fork_taken_mutex, &mutex_init_lvl)
		|| safe_mutex_init(&(*philo)->fork_mutex, &mutex_init_lvl)
		|| safe_mutex_init(&(*philo)->last_meal_timestamp_mutex,
			&mutex_init_lvl)
		|| create_philo_thread(*philo))
	{
		destroy_philo_mutexes(philo, mutex_init_lvl);
		free(*philo);
		return (true);
	}
	(*philo)->id = id;
	(*philo)->is_fork_taken = false;
	(*philo)->meals_count = 0;
	(*philo)->neighbour = NULL;
	(*philo)->env = env;
	return (false);
}

bool	init_philosophers(t_env *env)
{
	size_t			created_philos_count;
	t_philosopher	*curr_philo;

	if (init_philosopher(&env->first_philosopher, 1, env))
		return (true);
	created_philos_count = 1;
	curr_philo = env->first_philosopher;
	while (created_philos_count < env->philos_count)
	{
		if (init_philosopher(&curr_philo->neighbour, created_philos_count + 1,
			env))
		{
			env->philos_count = created_philos_count;
			free_philos(env);
			return (true);
		}
		created_philos_count++;
		curr_philo = curr_philo->neighbour;
	}
	curr_philo->neighbour = env->first_philosopher;
}

bool	init_env(int argc, char **argv, t_env *env)
{
	char	mutex_init_lvl;

	mutex_init_lvl = 0;
	if (safe_mutex_init(&env->start_mutex, &mutex_init_lvl)
		|| safe_mutex_init(&env->print_mutex, &mutex_init_lvl)
		|| safe_mutex_init(&env->have_eaten_max_meals_count_mutex,
			&mutex_init_lvl)
		|| safe_mutex_init(&env->end_of_simulation_mutex, &mutex_init_lvl))
	{
		destroy_env_mutexes(env, mutex_init_lvl);
		return (true);
	}
	env->first_philosopher = NULL;
	env->philos_count = philo_atoi(argv[1]);
	env->time_to_die = philo_atoi(argv[2]);
	env->time_to_eat = philo_atoi(argv[3]);
	env->time_to_sleep = philo_atoi(argv[4]);
	env->max_meals = philo_atoi(argv[5]);
	env->have_eaten_max_meals_count = 0;
	env->end_of_simulation = false;
}