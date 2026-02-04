/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:47:40 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 10:48:55 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

bool	init_philosopher(t_philosopher **philosopher, int id, t_env *env)
{
	*philosopher = malloc(sizeof(t_philosopher));
	if (!philosopher)
		return (true);
	if (MINIT(&(*philosopher)->is_fork_taken_mutex, NULL)
		|| MINIT(&(*philosopher)->fork_mutex, NULL)
		|| MINIT(&(*philosopher)->last_meal_usec_mutex, NULL)
		|| MINIT(&(*philosopher)->fork_count_mutex, NULL)
		|| MINIT(&(*philosopher)->eating_count_mutex, NULL))
		return (true);
	(*philosopher)->fork_count = 0;
	(*philosopher)->eating_count = 0;
	(*philosopher)->is_fork_taken = false;
	(*philosopher)->id = id;
	(*philosopher)->env = env;
	(*philosopher)->last_meal_usec = get_curr_usec();
		if (pthread_create(&(*philosopher)->thread, NULL, philosophy,
		*philosopher))
		return (true);
	return (false);
}

int main(int argc, char **argv)
{
	t_philosopher	*curr_philo;
	t_env			env;
	

	(void) argc;
	env.philo_count = atoi(argv[1]);
	env.end_of_simulation = false;
	env.time_to_die = atoi(argv[2]) * 1000;
	env.time_to_eat = atoi(argv[3]) * 1000;
	env.time_to_sleep = atoi(argv[4]) * 1000;
	if (argc == 6)
		env.max_meals = atoi(argv[5]);
	else
		env.max_meals = (size_t)(-1);
	if (MINIT(&env.start_mutex, NULL)
		|| MINIT(&env.end_of_simulation_mutex, NULL))
		return (1);
	MLOCK(&env.start_mutex);
	if (init_philosopher(&env.first_philosopher, 1, &env))
		return (1);
	curr_philo = env.first_philosopher;
	for (size_t i = 2; i <= env.philo_count; i++)
	{
		if (init_philosopher(&curr_philo->neighbour, i, &env))
			return (1);
		curr_philo = curr_philo->neighbour;
	}
	curr_philo->neighbour = env.first_philosopher;
	MUNLOCK(&env.start_mutex);
	env.usec_start_of_simulation = get_curr_usec();
	curr_philo = env.first_philosopher;
	size_t	total = 0;
	while (!env.end_of_simulation)
	{
		if (curr_philo == env.first_philosopher)
		{
			if (total == env.philo_count)
				return (1);
			total = 0;
		}
		if (is_dead(curr_philo))
		{
			// MLOCK(&env.end_of_simulation_mutex);
			// env.end_of_simulation = true;
			// MUNLOCK(&env.end_of_simulation_mutex);
			// usleep(env.time_to_eat + env.time_to_sleep);
			printf("%ld\t%zu,%d died\n", (get_curr_usec() - env.usec_start_of_simulation)/1000, curr_philo->id, curr_philo->fork_count);
			return (1);
		}
		MLOCK(&curr_philo->eating_count_mutex);
		total += (curr_philo->eating_count >= env.max_meals);
		MUNLOCK(&curr_philo->eating_count_mutex);
		curr_philo = curr_philo->neighbour;
		usleep(10);
	}
	return (0);
}