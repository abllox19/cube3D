/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dir_player.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 20:23:14 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:03:50 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	ini_direction(t_stock *intel, char dir)
{
	if (dir == 'S' || dir == 'N')
	{
		intel->dir_x = 0;
		intel->plane_y = 0;
		intel->dir_y = 1;
		intel->plane_x = 0.66;
		if (dir == 'N')
			intel->dir_y = -1;
		else
			intel->plane_x = -0.66;
	}
	else if (dir == 'E' || dir == 'W')
	{
		intel->dir_x = 1;
		intel->dir_y = 0;
		intel->plane_x = 0;
		intel->plane_y = 0.66;
		if (dir == 'W')
		{
			intel->dir_x = -1;
			intel->plane_y = -0.66;
		}
	}
}

void	find_player(t_stock *intel)
{
	int		i;
	int		y;
	char	player;

	i = 0;
	while (i < intel->size_array_row)
	{
		y = 0;
		while (y < intel->size_array_col)
		{
			player = intel->map[i][y];
			if (player == 'N' || player == 'S'
				||player == 'E' || player == 'W')
			{
				intel->posx = y + 0.5;
				intel->posy = i + 0.5;
				ini_direction(intel, player);
				intel->map[i][y] = '0';
				return ;
			}
			y++;
		}
		i++;
	}
	error_game(intel, "Player cannot be find");
}
