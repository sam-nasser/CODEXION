/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sanasser <samir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:00:00 by sanasser          #+#    #+#             */
/*   Updated: 2026/11/19 12:00:00 by sanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	parse_positive_int(char *str, int *result, int allow_zero)
{
	long		n;
	int			i;

	n = 0;
	i = 0;
	if (!str || !str[0])
		return (1);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (1);
		n = n * 10 + (str[i] - '0');
		if (n > INT_MAX)
			return (1);
		i++;
	}
	if (!allow_zero && n == 0)
		return (1);
	*result = (int)n;
	return (0);
}

int	parse_scheduler(char *str, int *scheduler)
{
	if (strcmp(str, "edf") == 0)
		*scheduler = EDF;
	else if (strcmp(str, "fifo") == 0)
		*scheduler = FIFO;
	else
		return (1);
	return (0);
}

int	parse_arguments(int argc, char **argv, t_data *config)
{
	if (argc != 9)
		return (1);
	if (parse_positive_int(argv[1], &config->number_of_coders, 0)
		|| parse_positive_int(argv[2], &config->time_to_burnout, 0)
		|| parse_positive_int(argv[3], &config->time_to_compile, 0)
		|| parse_positive_int(argv[4], &config->time_to_debug, 0)
		|| parse_positive_int(argv[5], &config->time_to_refactor, 0)
		|| parse_positive_int(argv[6],
			&config->number_of_compiles_required, 0)
		|| parse_positive_int(argv[7], &config->dongle_cooldown, 1)
		|| parse_scheduler(argv[8], &config->scheduler))
		return (1);
	return (0);
}
