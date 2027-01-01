/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/13 12:38:22 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/17 19:48:06 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	init_slacks(t_stock **slack)
{
	*slack = (t_stock *)malloc(sizeof(t_stock));
	if (!*slack)
		return ;
	ft_bzero(*slack, sizeof(**slack));
}

void	free_map(char **map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

int	check_map_sup(char **map, int len)
{
	int	i;

	if (!check_wall_line(map[0], '1') || !check_wall_line(map[len - 1], '1'))
	{
		free_map(map);
		return (0);
	}
	i = 0;
	while (i < len)
	{
		if (!check_wall_col(map[i], '1') || !check_air_map(map[i],
				ft_strlen(map[0])))
		{
			free_map(map);
			return (0);
		}
		i++;
	}
	return (1);
}

void	place_joueur(char **map, int len, t_stock *slack)
{
	int		a;
	int		b;

	a = 0;
	while (a < len)
	{
		b = 0;
		while (map[a][b])
		{
			if (map[a][b] == 'N' || map[a][b] == 'S'
					|| map[a][b] == 'W' || map[a][b] == 'E')
			{
				slack->vue = map[a][b];
				map[a][b] = 'P';
			}
			b++;
		}
		a++;
	}
	return ;
}

int	check_map(char *av)
{
	int		len;
	t_stock	*slack;

	init_slacks(&slack);
	init_map(av, slack);
	if (!slack->map)
		return (0);
	len = ft_count_words(slack->map);
	if (check_lettre(slack->map, len, "NSEW") != 1)
		quit(slack, 1);
	if (!check_lettre_plus(slack->map, len))
		quit(slack, 1);
	place_joueur(slack->map, len, slack);
	check_dir(slack->map, col_cmp(slack->map, 'P'), line_cmp(slack->map, 'P'));
	if (find_obj(slack->map, 'x', len))
		quit(slack, 1);
	quit(slack, 0);
	return (1);
}
