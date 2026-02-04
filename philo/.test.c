/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 11:40:42 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 21:01:56 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <stdbool.h>

#define MLOCK		pthread_mutex_lock
#define MUNLOCK		pthread_mutex_unlock
#define MINIT		pthread_mutex_init
#define MDESTROY	pthread_mutex_destroy

typedef struct s_env
{
	struct s_philosopher	*first_philosopher;
	long					time_to_eat;
	long					time_to_sleep;
	long					time_to_die;
	size_t					max_meals;
	long					usec_start_of_simulation;
	pthread_mutex_t			start_mutex;
	pthread_mutex_t			print_mutex;
	pthread_mutex_t			end_of_simulation_mutex;
	bool					end_of_simulation;
	size_t					philos_count;
}	t_env;

typedef struct s_philosopher
{
	pthread_t				thread;
	size_t					id;
	pthread_mutex_t			fork_mutex;
	pthread_mutex_t			is_fork_taken_mutex;
	bool					is_fork_taken;
	pthread_mutex_t			eating_count_mutex;
	size_t					eating_count;
	bool					flag;
	pthread_mutex_t			last_meal_usec_mutex;
	long					last_meal_usec;
	struct s_philosopher	*neighbour;
	t_env					*env;
	pthread_mutex_t			fork_count_mutex;
	char					fork_count;
}	t_philosopher;

void	wait_fork_taken(t_philosopher *philosopher)
{
	while (true)
	{
		MLOCK(&philosopher->is_fork_taken_mutex);
		if (philosopher->is_fork_taken)
		{
			MUNLOCK(&philosopher->is_fork_taken_mutex);
			break ;
		}
		MUNLOCK(&philosopher->is_fork_taken_mutex);
		usleep(10);
	}
}

long	get_curr_usec(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000000L + time.tv_usec);
}

void	take_fork(t_philosopher *philosopher)
{
	MLOCK(&philosopher->fork_mutex);
	// if (philosopher->id % 2)
	// 	printf("%zu: ah1\n", philosopher->id);
	MLOCK(&philosopher->is_fork_taken_mutex);
	// if (philosopher->id % 2)
	// 	printf("%zu: ah2\n", philosopher->id);
	philosopher->is_fork_taken = true;
	MUNLOCK(&philosopher->is_fork_taken_mutex);
}

void	return_fork(t_philosopher *philosopher)
{
	MUNLOCK(&philosopher->fork_mutex);
	// printf("%zu: uh1\n", philosopher->id);
	MLOCK(&philosopher->is_fork_taken_mutex);
	// printf("%zu: uh2\n", philosopher->id);
	philosopher->is_fork_taken = false;
	MUNLOCK(&philosopher->is_fork_taken_mutex);
}

void	wait_for_start(t_env *env)
{
	MLOCK(&env->start_mutex);
	MUNLOCK(&env->start_mutex);
}

bool	is_end_of_simulation(t_env *env)
{
	bool	res;

	MLOCK(&env->end_of_simulation_mutex);
	res = env->end_of_simulation;
	MUNLOCK(&env->end_of_simulation_mutex);
	return (res);
}

void	*philosophy(void *void_philosopher)
{
	t_philosopher	*philosopher;

	philosopher = void_philosopher;
	wait_for_start(philosopher->env);
	if (!(philosopher->id % 2))
		wait_fork_taken(philosopher);
	else if (philosopher->id == philosopher->env->philos_count)
		wait_fork_taken(philosopher->neighbour);
	while (!is_end_of_simulation(philosopher->env))
	{

	philosopher->fork_count = 0;

		printf("%ld\t%zu,%d is thinking\n", (get_curr_usec() - philosopher->env->usec_start_of_simulation)/1000, philosopher->id, philosopher->fork_count);
		take_fork(philosopher);

	printf("%ld\t%zu,%d took a fork: %zu\n", (get_curr_usec() - philosopher->env->usec_start_of_simulation)/1000, philosopher->id, philosopher->fork_count, philosopher->id);
		philosopher->fork_count++; 

		take_fork(philosopher->neighbour);

	printf("%ld\t%zu,%d took a fork: %zu\n", (get_curr_usec() - philosopher->env->usec_start_of_simulation)/1000, philosopher->id, philosopher->fork_count, philosopher->neighbour->id);
		philosopher->fork_count++; 
		
		printf("%ld\t%zu,%d is eating\n", (get_curr_usec() - philosopher->env->usec_start_of_simulation)/1000, philosopher->id, philosopher->fork_count);
		usleep(philosopher->env->time_to_eat);
		MLOCK(&philosopher->last_meal_usec_mutex);
		MLOCK(&philosopher->eating_count_mutex);
		philosopher->eating_count++;
		philosopher->last_meal_usec = get_curr_usec();
		MUNLOCK(&philosopher->last_meal_usec_mutex);
		MUNLOCK(&philosopher->eating_count_mutex);
		return_fork(philosopher->neighbour);
		return_fork(philosopher);
	philosopher->fork_count = 0;
		printf("%ld\t%zu,%d is sleeping\n", (get_curr_usec() - philosopher->env->usec_start_of_simulation)/1000, philosopher->id, philosopher->fork_count);
		usleep(philosopher->env->time_to_sleep);
	}
	return (NULL);
}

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

bool	is_dead(t_philosopher *philosopher)
{
	bool	res;

	MLOCK(&philosopher->last_meal_usec_mutex);
	res = (get_curr_usec() - philosopher->last_meal_usec
		>= philosopher->env->time_to_die);
	MUNLOCK(&philosopher->last_meal_usec_mutex);
	return (res);
}

int main(int argc, char **argv)
{
	t_philosopher	*curr_philo;
	t_env			env;
	

	(void) argc;
	env.philos_count = atoi(argv[1]);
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
	for (size_t i = 2; i <= env.philos_count; i++)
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
			if (total == env.philos_count)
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
