/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   program_routine.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:48:56 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:48:56 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	take_dongle(t_dongle *take_dongle, t_coder *coder)
{
	struct timespec	time_seconds;

	pthread_mutex_lock(&take_dongle->dongle_lock);
	add_queue(take_dongle, coder);
	while (get_current_time() < take_dongle->avaliable_at
		&& take_dongle->waiting[0] != coder)
	{
		pthread_mutex_lock(&coder->check_death);
		if (coder->is_death)
		{
			pthread_mutex_unlock(&coder->check_death);
			pthread_mutex_unlock(&take_dongle->dongle_lock);
			return (0);
		}
		pthread_mutex_unlock(&coder->check_death);
		time_seconds.tv_sec = take_dongle->avaliable_at / 1000;
		time_seconds.tv_nsec = (take_dongle->avaliable_at % 1000) * 1000000;
		pthread_cond_timedwait(&take_dongle->cond, &take_dongle->dongle_lock,
			&time_seconds);
	}
	delete_queue(take_dongle, coder);
	print_msg("has taken a dongle", coder);
	return (1);
}

static void	compile(t_coder *coder)
{
	t_dongle	*first_dongle;
	t_dongle	*second_dongle;

	first_dongle = coder->right;
	second_dongle = coder->left;
	if ((coder->id % 2) == 0)
	{
		first_dongle = coder->left;
		second_dongle = coder->right;
	}
	if (!take_dongle(first_dongle, coder))
		return ;
	if (!take_dongle(second_dongle, coder))
	{
		let_go_dongle(first_dongle, coder);
		return ;
	}
	print_msg("is compiling", coder);
	coder->start_compiling = get_current_time();
	ft_usleep(coder->config.time_to_compile, coder);
	let_go_dongle(first_dongle, coder);
	let_go_dongle(second_dongle, coder);
	pthread_mutex_lock(&coder->check_death);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->check_death);
}

static void	debug(t_coder *coder)
{
	print_msg("is debbugging", coder);
	ft_usleep(coder->config.time_to_debug, coder);
}

static void	refactor(t_coder *coder)
{
	print_msg("is refractoring", coder);
	ft_usleep(coder->config.time_to_refactor, coder);
}

void	*program_routine(void *p_coder)
{
	t_coder	*coder;

	coder = (t_coder *)p_coder;
	if (coder->config.number_of_coders == 1)
	{
		take_dongle(coder->right, coder);
		pthread_mutex_unlock(&coder->right->dongle_lock);
		usleep(coder->config.time_to_burnout * 1000);
		return (NULL);
	}
	while (1)
	{
		pthread_mutex_lock(&coder->check_death);
		if (coder->compiles_done == coder->config.compiles_required
			|| coder->is_death)
		{
			pthread_mutex_unlock(&coder->check_death);
			break ;
		}
		pthread_mutex_unlock(&coder->check_death);
		compile(coder);
		debug(coder);
		refactor(coder);
	}
	return (NULL);
}
