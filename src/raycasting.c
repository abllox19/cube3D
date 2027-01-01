/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 20:57:15 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:02:57 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	draw_textured_floor_and_ceiling(t_stock *intel)
{
	int				y;
	int				x;
	unsigned int	*img;

	img = (unsigned int *)intel->img_addr;
	y = intel->screen_height / 2;
	while (y < intel->screen_height)
	{
		x = 0;
		while (x < intel->screen_width)
		{
			img[y * intel->screen_width + x] = intel->floor_color;
			img[(intel->screen_height - y - 1)
				* intel->screen_width + x] = intel->ciel_color;
			x++;
		}
		y++;
	}
}

void	init_ray_dda(t_stock *intel, int x)
{
	intel->camera_x = 2 * x / (double)intel->screen_width - 1;
	intel->ray_dir_x = intel->dir_x + intel->plane_x * intel->camera_x;
	intel->ray_dir_y = intel->dir_y + intel->plane_y * intel->camera_x;
	intel->map_x = (int)(intel->posx);
	intel->map_y = (int)(intel->posy);
	intel->delta_dist_x = fabs(1 / intel->ray_dir_x);
	intel->delta_dist_y = fabs(1 / intel->ray_dir_y);
	intel->hit = 0;
}

void	init_ray(t_stock *intel)
{
	if (intel->ray_dir_x < 0)
	{
		intel->step_x = -1;
		intel->side_dist_x = (intel->posx - intel->map_x) * intel->delta_dist_x;
	}
	else
	{
		intel->step_x = 1;
		intel->side_dist_x = (intel->map_x + 1.0 - intel->posx)
			* intel->delta_dist_x;
	}
	if (intel->ray_dir_y < 0)
	{
		intel->step_y = -1;
		intel->side_dist_y = (intel->posy - intel->map_y)
			* intel->delta_dist_y;
	}
	else
	{
		intel->step_y = 1;
		intel->side_dist_y = (intel->map_y + 1.0 - intel->posy)
			* intel->delta_dist_y;
	}
}

void	init_dda(t_stock *intel)
{
	nrm_init_dda(intel);
	if (intel->side == 0)
		intel->perp_wall_dist = (intel->map_x - intel->posx
				+ (1 - intel->step_x) / 2.0) / intel->ray_dir_x;
	else
		intel->perp_wall_dist = (intel->map_y - intel->posy
				+ (1 - intel->step_y) / 2.0) / intel->ray_dir_y;
}

void	raycasting(t_stock *intel)
{
	int	x;
	int	tex_id;

	draw_textured_floor_and_ceiling(intel);
	x = 0;
	while (x < intel->screen_width)
	{
		init_ray_dda(intel, x);
		init_ray(intel);
		init_dda(intel);
		params_line(intel);
		tex_id = get_texture_id(intel);
		draw_texture_line(intel, x, tex_id);
		x++;
	}
}
