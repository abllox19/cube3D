/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/03 18:36:56 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/18 20:09:09 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	find_pnj(char **map, char c)
{
	int	a;
	int	b;

	a = 0;
	while (map[a])
	{
		b = 0;
		while (map[a][b])
		{
			if (map[a][b] == 'P')
			{
				if (c == 'x')
					return (a);
				else
					return (b);
			}
			b++;
		}
		a++;
	}
	return (0);
}

int	key_press(int keycode, void *param)
{
	t_stock	*slack;

	slack = (t_stock *)param;
	if (keycode == 119)
		slack->key_w = 1;
	else if (keycode == 115)
		slack->key_s = 1;
	else if (keycode == 97)
		slack->key_a = 1;
	else if (keycode == 100)
		slack->key_d = 1;
	else if (keycode == 65361)
		slack->key_left = 1;
	else if (keycode == 65363)
		slack->key_right = 1;
	else if (keycode == 65307)
		close_window(slack);
	return (0);
}

int	ex(void)
{
	printf("Error\n");
	exit (1);
}

int	quit(t_stock *slack, int i)
{
	if (slack)
	{
		if (slack->map)
		{
			free_map(slack->map);
			slack->map = NULL;
		}
		ft_free_texture(slack);
		if (slack->mlx_ptr && slack->win_ptr)
		{
			mlx_destroy_window(slack->mlx_ptr, slack->win_ptr);
			slack->win_ptr = NULL;
		}
		if (slack->mlx_ptr)
		{
			mlx_destroy_display(slack->mlx_ptr);
			free(slack->mlx_ptr);
			slack->mlx_ptr = NULL;
		}
		free(slack);
		slack = NULL;
	}
	if (i == 1)
		ex();
	return (1);
}

int	close_window(t_stock *slack)
{
	(void)slack;
	quit(slack, 0);
	exit(1);
	return (0);
}
