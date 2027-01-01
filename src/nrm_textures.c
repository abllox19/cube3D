/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nrm_textures.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 12:07:07 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:02:54 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	nrm_get_pcolor_in_texture(t_stock *intel, unsigned int
	*img, t_tex texs, int x)
{
	double			step;
	int				draw_start_original;
	double			tex_pos;
	unsigned int	color;
	int				y;

	step = (double)intel->tex_height / texs.line_height;
	draw_start_original = -texs.line_height / 2 + intel->screen_height / 2;
	tex_pos = (intel->draw_start - draw_start_original) * step;
	y = intel->draw_start;
	while (y < intel->draw_end)
	{
		texs.tex_y = (int)tex_pos;
		if (texs.tex_y < 0)
			texs.tex_y = 0;
		else if (texs.tex_y >= intel->tex_height)
			texs.tex_y = intel->tex_height - 1;
		color = intel->texture_data[texs.tex_id][texs.tex_y
			* intel->tex_width + texs.tex_x];
		if (x >= 0 && x < intel->screen_width
			&& y >= 0 && y < intel->screen_height)
			img[y * intel->screen_width + x] = color;
		tex_pos += step;
		y++;
	}
}

void	nrm_check_side(t_stock *intel, int *tex_x)
{
	if (intel->side == 0)
	{
		if (intel->ray_dir_x < 0)
			*tex_x = TEX_WIDTH - *tex_x - 1;
	}
	else
	{
		if (intel->ray_dir_y > 0)
			*tex_x = TEX_WIDTH - *tex_x - 1;
	}
}
