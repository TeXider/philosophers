/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:47:40 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 12:04:17 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool	init_philosopher(t_philosopher **philo, int id, t_env *env)
{
	char	mutex_init_lvl;

	*philo = malloc(sizeof(t_philosopher));
	if (!*philo)
	{
		throw_error("malloc()");
		return (true);
	}
	mutex_init_lvl = 0;
	if (safe_mutex_init(&(*philo)->is_fork_taken_mutex, &mutex_init_lvl)
		|| safe_mutex_init(&(*philo)->fork_mutex, &mutex_init_lvl)
		|| safe_mutex_init(&(*philo)->last_meal_timestamp_mutex,
			&mutex_init_lvl)
		|| pthread_create(&(*philo)->thread, NULL, philosophy, *philo))
	{
		destroy_philo_mutexes(philo, mutex_init_lvl);
		free(*philo);
		*philo = NULL;
		return (true);
	}
	(*philo)->id = id;
	(*philo)->is_fork_taken = false;
	(*philo)->meals_count = 0;
	(*philo)->env = env;
	return (false);
}

int main(int argc, char **argv)
{
	t_env	env;

	if (argc < 2 || argc > 6)
	{
		print_hint();
		return (1);
	}
	if (init_env(argc, argv, &env))
		return (1);
	pthread_mutex_lock(&env.start_mutex);
	if (init_philosophers(&env))
	{
		pthread_mutex_unlock(&env.start_mutex);
		destroy_env_mutexes(&env, 4);
		return (1);
	}
	env.start_timestamp = curr_timestamp();
	pthread_mutex_unlock(&env.start_mutex);
	while (!is_end_of_simulation(&env))
	{
		check_on_philos(&env);
		usleep(1000);
	}
	end_philophers(&env);
	return (0);
}
