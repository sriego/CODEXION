/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:49:02 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:49:02 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_finish_job(t_coder *coders)
{
	int	nb_coders;
	int	i;

	nb_coders = coders[0].config.number_of_coders;
	i = 0;
	while (i < nb_coders)
	{
		pthread_mutex_lock(&coders[i].check_death);
		if (coders[i].compiles_done < coders[i].config.compiles_required)
		{
			pthread_mutex_unlock(&coders[i].check_death);
			return (0);
		}
		pthread_mutex_unlock(&coders[i].check_death);
		i++;
	}
	return (1);
}

static void	set_deaths(t_coder *coders)
{
	int	nb_coders;
	int	i;

	nb_coders = coders[0].config.number_of_coders;
	i = 0;
	while (i < nb_coders)
	{
		pthread_mutex_lock(&coders[i].check_death);
		coders[i].is_death = 1;
		pthread_mutex_unlock(&coders[i].check_death);
		i++;
	}
}

static int	check_deaths(t_coder *coders)
{
	int		total;
	int		i;
	size_t	time;

	total = coders[0].config.number_of_coders;
	i = 0;
	while (i < total)
	{
		pthread_mutex_lock(&coders[i].check_death);
		time = coders[i].start_compiling + coders[i].config.time_to_burnout;
		if (time < get_current_time())
		{
			pthread_mutex_unlock(&coders[i].check_death);
			set_deaths(coders);
			pthread_mutex_lock(coders[i].terminal_lock);
			time = get_current_time() - coders[i].start_time;
			printf("%zu %d burned out\n", time, coders[i].id);
			pthread_mutex_unlock(coders[i].terminal_lock);
			return (1);
		}
		pthread_mutex_unlock(&coders[i].check_death);
		i++;
	}
	return (0);
}

void	*monitorize(void *p_monitor)
{
	t_monitor	*monitor;
	t_coder		*coders;

	monitor = (t_monitor *)p_monitor;
	coders = monitor->coders;
	while (1)
	{
		if (check_finish_job(coders) || check_deaths(coders))
			break ;
	}
	return (NULL);
}
