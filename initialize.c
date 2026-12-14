/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:49:08 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:49:08 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_coders(t_coder *coders)
{
	int	i;
	int	total;

	total = coders[0].config.number_of_coders;
	i = 0;
	while (i < total)
	{
		pthread_create(&coders[i].thread, NULL,
			program_routine, (void *)&coders[i]);
		i++;
	}
	i = 0;
	while (i < total)
	{
		pthread_join(coders[i].thread, NULL);
		i++;
	}
}

static int	create_dongle_right(t_coder *coder)
{
	coder->right = malloc(sizeof(t_dongle));
	if (!coder->right)
		return (0);
	pthread_cond_init(&coder->right->cond, NULL);
	pthread_mutex_init(&coder->right->dongle_lock, NULL);
	coder->right->size = 0;
	coder->right->avaliable_at = get_current_time();
	coder->right->waiting[0] = NULL;
	coder->right->waiting[1] = NULL;
	return (1);
}

static int	set_up_coders(t_coder *coders,
	t_config config, pthread_mutex_t *lock)
{
	int		i;
	size_t	start_time;

	i = 0;
	start_time = get_current_time();
	while (i < config.number_of_coders)
	{
		coders[i].id = i + 1;
		coders[i].compiles_done = 0;
		coders[i].is_death = 0;
		coders[i].start_time = start_time;
		coders[i].start_compiling = start_time;
		coders[i].config = config;
		pthread_mutex_init(&coders[i].check_death, NULL);
		coders[i].terminal_lock = lock;
		if (i != 0)
			coders[i].left = coders[i - 1].right;
		if (!create_dongle_right(&coders[i]))
			return (0);
		i++;
	}
	coders[0].left = coders[config.number_of_coders - 1].right;
	return (1);
}

int	init_monitor(t_monitor *monitor, t_config config)
{
	pthread_mutex_t	terminal_lock;

	monitor->coders = malloc(sizeof(t_coder) * config.number_of_coders);
	if (!monitor->coders)
		return (0);
	pthread_mutex_init(&terminal_lock, NULL);
	if (!set_up_coders(monitor->coders, config, &terminal_lock))
		return (0);
	pthread_create(&monitor->thread, NULL, monitorize, (void *)monitor);
	init_coders(monitor->coders);
	pthread_join(monitor->thread, NULL);
	return (1);
}
