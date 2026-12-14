/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:48:48 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:48:48 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

size_t	get_current_time(void)
{
	struct timeval	tv;
	int				ms;

	gettimeofday(&tv, NULL);
	ms = (tv.tv_sec * 1000LL) + (tv.tv_usec / 1000);
	return (ms);
}

void	let_go_dongle(t_dongle *let_go_dongle, t_coder *coder)
{
	size_t	aux;

	aux = (get_current_time() + coder->config.dongle_cooldown);
	let_go_dongle->avaliable_at = aux;
	pthread_cond_broadcast(&let_go_dongle->cond);
	pthread_mutex_unlock(&let_go_dongle->dongle_lock);
}

void	let_go_coders(t_coder *coders)
{
	int	i;
	int	total_coders;

	i = 0;
	total_coders = coders[0].config.number_of_coders;
	while (i < total_coders)
	{
		if (coders[i].right != NULL)
		{
			pthread_mutex_destroy(&coders[i].right->dongle_lock);
			pthread_cond_destroy(&coders[i].right->cond);
			pthread_mutex_destroy(&coders[i].check_death);
			free(coders[i].right);
			coders[i].right = NULL;
		}
		i++;
	}
	free(coders);
}

void	print_msg(char *msg, t_coder *coder)
{
	size_t	time;

	pthread_mutex_lock(&coder->check_death);
	if (coder->is_death)
	{
		pthread_mutex_unlock(&coder->check_death);
		return ;
	}
	pthread_mutex_unlock(&coder->check_death);
	pthread_mutex_lock(coder->terminal_lock);
	time = (get_current_time() - coder->start_time);
	printf("%zu %d %s\n", time, coder->id, msg);
	pthread_mutex_unlock(coder->terminal_lock);
}

void	ft_usleep(size_t time_to_sleep, t_coder *coder)
{
	pthread_mutex_lock(&coder->check_death);
	if (coder->is_death != 0)
	{
		pthread_mutex_unlock(&coder->check_death);
		return ;
	}
	pthread_mutex_unlock(&coder->check_death);
	usleep(time_to_sleep * 1000);
}
