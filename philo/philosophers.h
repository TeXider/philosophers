/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 22:17:08 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 10:51:24 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <stdbool.h>

# define THINKING 0
# define TOOK_FORK 1
# define EATING 2
# define SLEEPING 3

typedef struct s_env
{
	struct s_philosopher	*first_philosopher;
	size_t					philo_count;
	time_t					time_to_eat;
	time_t					time_to_sleep;
	time_t					time_to_die;
	size_t					max_meals;
	time_t					start_timestamp;
	pthread_mutex_t			start_mutex;
	pthread_mutex_t			print_mutex;
	pthread_mutex_t			end_of_simulation_mutex;
	bool					end_of_simulation;
}	t_env;

typedef struct s_philosopher
{
	pthread_t				thread;
	size_t					id;
	pthread_mutex_t			fork_mutex;
	pthread_mutex_t			is_fork_taken_mutex;
	bool					is_fork_taken;
	size_t					meals_count;
	bool					has_eaten_all_meals;
	pthread_mutex_t			last_meal_timestamp_mutex;
	time_t					last_meal_timestamp;
	struct s_philosopher	*neighbour;
	t_env					*env;
}	t_philosopher;

void	wait_fork_taken(t_philosopher *philosopher);
void	take_fork(t_philosopher *philosopher);
void	return_fork(t_philosopher *philosopher);

#endif