/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   boolean_mutexes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 10:43:05 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 11:37:41 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

bool	is_end_of_simulation(t_env *env)
{
	bool	res;

	MLOCK(&env->end_of_simulation_mutex);
	res = env->end_of_simulation;
	MUNLOCK(&env->end_of_simulation_mutex);
	return (res);
}

bool	is_dead(t_philosopher *philosopher)
{
	bool	res;

	MLOCK(&philosopher->last_meal_timestamp_mutex);
	res = (curr_timestamp() - philosopher->last_meal_timestamp
		>= philosopher->env->time_to_die);
	MUNLOCK(&philosopher->last_meal_timestamp_mutex);
	return (res);
}