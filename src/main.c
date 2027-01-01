/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/11 16:47:24 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/23 19:24:18 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	init_slack(t_stock **slack, char *av)
{
	*slack = (t_stock *)malloc(sizeof(t_stock));
	if (!*slack)
		return (0);
	ft_bzero(*slack, sizeof(**slack));
	init_map(av, *slack);
	(*slack)->posx = find_pnj((*slack)->map, 'x');
	(*slack)->posy = find_pnj((*slack)->map, 'y');
	return (1);
}

int	main(int ac, char **av, char **env)
{
	int	i;

	i = 0;
	if (ac != 2 || *env == NULL)
	{
		printf("Error !\n");
		return (0);
	}	
	while (av[1][i])
		i++;
	i -= 4;
	if (av[1][i] == '.' && av[1][i +1] == 'c' &&
			av[1][i +2] == 'u' && av[1][i +3] == 'b')
		sup_main(av[1]);
	else
		write(2, "error ficher non compatible\n", 27);
	return (0);
}

int	sup_main(char *av)
{
	t_stock	*slack;

	slack = NULL;
	if (!check_map(av))
	{
		write(2, "Error\n", 6);
		exit(1);
	}
	if (!init_slack(&slack, av))
		return (1);
	map_rec(slack);
	run(slack);
	return (0);
}
