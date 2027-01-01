/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_img.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 22:37:26 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/03 16:43:08 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	draw_image(t_stock *slack, void *win_ptr, void *img, char target)
{
	t_int	nb;

	nb.img_width = 32;
	nb.img_height = 32;
	nb.y = 0;
	nb.a = 0;
	while (slack->map[nb.a])
	{
		nb.x = 0;
		nb.b = 0;
		while (slack->map[nb.a][nb.b])
		{
			if (slack->map[nb.a][nb.b] == target)
				mlx_put_image_to_window(slack->mlx_ptr,
					win_ptr, img, nb.x, nb.y);
			nb.x += nb.img_width;
			nb.b++;
		}
		nb.y += nb.img_height;
		nb.a++;
	}
}
