/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: almighty <almighty@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 09:59:45 by almighty          #+#    #+#             */
/*   Updated: 2026/02/04 10:01:23 by almighty         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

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

void	take_fork(t_philosopher *philosopher)
{
	MLOCK(&philosopher->fork_mutex);
	MLOCK(&philosopher->is_fork_taken_mutex);
	philosopher->is_fork_taken = true;
	MUNLOCK(&philosopher->is_fork_taken_mutex);
}

void	return_fork(t_philosopher *philosopher)
{
	MUNLOCK(&philosopher->fork_mutex);
	MLOCK(&philosopher->is_fork_taken_mutex);
	philosopher->is_fork_taken = false;
	MUNLOCK(&philosopher->is_fork_taken_mutex);
}