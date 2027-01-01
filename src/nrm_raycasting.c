/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nrm_raycasting.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 11:38:43 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:02:49 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	params_line(t_stock *intel)
{
	if (intel->perp_wall_dist > 0)
		intel->line_height = (int)(intel->screen_height
				/ intel->perp_wall_dist);
	else
		intel->line_height = intel->screen_height;
	intel->o_start = -intel->line_height / 2 + intel->screen_height / 2;
	intel->o_end = intel->line_height / 2 + intel->screen_height / 2;
	intel->draw_start = intel->o_start;
	if (intel->draw_start < 0)
		intel->draw_start = 0;
	intel->draw_end = intel->o_end;
	if (intel->draw_end >= intel->screen_height)
		intel->draw_end = intel->screen_height - 1;
	intel->step = (double)intel->tex_height / intel->line_height;
	intel->tex_pos = (intel->draw_start - intel->o_start) * intel->step;
	if (intel->side == 0)
		intel->wall_x = intel->posy + intel->perp_wall_dist * intel->ray_dir_y;
	else
		intel->wall_x = intel->posx + intel->perp_wall_dist * intel->ray_dir_x;
	intel->wall_x -= floor(intel->wall_x);
	intel->tex_x = (int)(intel->wall_x * intel->tex_width);
	if ((intel->side == 0 && intel->ray_dir_x > 0)
		|| (intel->side == 1 && intel->ray_dir_y < 0))
		intel->tex_x = intel->tex_width - intel->tex_x - 1;
}

void	nrm_init_dda(t_stock *intel)
{
	while (intel->hit == 0)
	{
		if (intel->side_dist_x < intel->side_dist_y)
		{
			intel->side_dist_x += intel->delta_dist_x;
			intel->map_x += intel->step_x;
			intel->side = 0;
		}
		else
		{
			intel->side_dist_y += intel->delta_dist_y;
			intel->map_y += intel->step_y;
			intel->side = 1;
		}
		if (intel->map_y >= 0 && intel->map_y < intel->size_array_row
			&& intel->map_x >= 0 && intel->map_x < intel->size_array_col)
		{
			if (intel->map[intel->map_y][intel->map_x] == '1')
				intel->hit = 1;
		}
		else
			intel->hit = 1;
	}
}
