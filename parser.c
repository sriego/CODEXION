/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:48:59 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:53:39 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	str_is_digit(char *src)
{
	int	i;

	i = 0;
	while (i < (int) strlen(src))
	{
		if (src[i] < '0' || src[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	check_digit(char **argv)
{
	int	i;

	i = 1;
	while (i < 8)
	{
		if (!str_is_digit(argv[i]))
			return (0);
		i++;
	}
	return (1);
}

int	check_errors(t_config *config, char **argv)
{
	if (!check_digit(argv))
		return (0);
	config->number_of_coders = atoi(argv[1]);
	if (config->number_of_coders < 1)
		return (0);
	config->time_to_burnout = atoi(argv[2]);
	config->time_to_compile = atoi(argv[3]);
	config->time_to_debug = atoi(argv[4]);
	config->time_to_refactor = atoi(argv[5]);
	config->compiles_required = atoi(argv[6]);
	config->dongle_cooldown = atoi(argv[7]);
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = EDF;
	else
		return (0);
	return (1);
}
