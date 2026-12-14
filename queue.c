/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:48:54 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:48:54 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	add_queue(t_dongle *dongle, t_coder *coder)
{
	size_t	first_time;
	size_t	coder_time;

	if (dongle->size == 0)
	{
		dongle->waiting[0] = coder;
		dongle->size = 1;
		return ;
	}
	if (coder->config.scheduler == EDF)
	{
		first_time = dongle->waiting[0]->start_compiling
			+ dongle->waiting[0]->config.time_to_burnout;
		coder_time = coder->start_compiling
			+ coder->config.time_to_burnout;
		if (first_time < coder_time)
		{
			dongle->waiting[1] = dongle->waiting[0];
			dongle->waiting[0] = coder;
			return ;
		}
	}
	dongle->waiting[1] = coder;
	dongle->size = 2;
}

void	delete_queue(t_dongle *dongle, t_coder *coder)
{
	if (dongle->waiting[0] == coder)
	{
		dongle->waiting[0] = dongle->waiting[1];
		dongle->waiting[1] = NULL;
		dongle->size--;
	}
	else if (dongle->waiting[1] == coder)
	{
		dongle->waiting[1] = NULL;
		dongle->size--;
	}
}
