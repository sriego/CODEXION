/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sriego-d@student.42madrid.com <sriego-d    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:49:05 by sriego-d@st       #+#    #+#             */
/*   Updated: 2026/11/24 12:58:26 by sriego-d@st      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	config;
	t_monitor	monitor;

	if ((argc != 9) || !check_errors(&config, argv))
	{
		write(2, "ERROR\n", 6);
		return (1);
	}
	if (!init_monitor(&monitor, config))
	{
		write(2, "ERROR\n", 6);
		return (1);
	}
	let_go_coders(monitor.coders);
	return (0);
}
