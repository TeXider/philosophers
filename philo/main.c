/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:47:40 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 21:28:54 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	check_on_philos(t_env *env)
{
	t_philosopher	*curr_philo;
	size_t			i;

	curr_philo = env->first_philosopher;
	i = -1;
	while (++i < env->philos_count)
	{
		if (is_dead(curr_philo))
		{
			MLOCK(&env->end_of_simulation_mutex);
			env->end_of_simulation = true;
			MUNLOCK(&env->end_of_simulation_mutex);
		}
		curr_philo = curr_philo->neighbour;
	}
	if (max_meals_eaten(env))
	{
		MLOCK(&env->end_of_simulation_mutex);
		env->end_of_simulation = true;
		MUNLOCK(&env->end_of_simulation_mutex);
	}
}

int	main(int argc, char **argv)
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
