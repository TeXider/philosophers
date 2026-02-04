/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:38:59 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 11:44:38 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

time_t	curr_timestamp(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000000L + time.tv_usec);
}

bool	safe_mutex_init(pthread_mutex_t *mutex, char *mutex_init_lvl)
{
	if (pthread_mutex_init(mutex, NULL))
		return (true);
	(*mutex_init_lvl)++;
	return (false);
}

void	wait_for_start(t_env *env)
{
	MLOCK(&env->start_mutex);
	MUNLOCK(&env->start_mutex);
}

void	update_last_meal(t_philosopher *philosopher)
{
	MLOCK(&philosopher->last_meal_timestamp_mutex);
	philosopher->last_meal_timestamp = curr_timestamp();
	MUNLOCK(&philosopher->last_meal_timestamp_mutex);
}
