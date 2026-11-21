/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main_runtime.h"

int	main(int argc, char **argv)
{
	t_data		config;
	t_runtime	r;
	int			result;

	if (parse_arguments(argc, argv, &config))
		return (fprintf(stderr, "Error: invalid arguments\n"), 1);
	memset(&r, 0, sizeof(r));
	if (allocate_runtime(&r, config.number_of_coders)
		|| init_runtime(&r, &config))
	{
		cleanup_runtime(&r);
		return (fprintf(stderr, "Error: initialization failed\n"), 1);
	}
	result = run_runtime(&r);
	cleanup_runtime(&r);
	return (result);
}
