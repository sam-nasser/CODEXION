/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: samir <samir@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 17:22:35 by samir             #+#    #+#             */
/*   Updated: 2026/11/09 17:29:52 by samir            ###   ########.fr       */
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
