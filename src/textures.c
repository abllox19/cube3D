/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 17:24:45 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:03:00 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	get_path_img(t_stock *intel, int *h, int *w)
{
	intel->texture_nord[ft_strlen(intel->texture_nord) - 1] = '\0';
	intel->texture_sud[ft_strlen(intel->texture_sud) - 1] = '\0';
	intel->texture_est[ft_strlen(intel->texture_est) - 1] = '\0';
	intel->texture_ouest[ft_strlen(intel->texture_ouest) - 1] = '\0';
	intel->textures[0] = mlx_xpm_file_to_image(intel->mlx_ptr,
			intel->texture_nord, w, h);
	if (!intel->textures[0])
		error_game(intel, "Error loading texture (Nord)");
	intel->textures[1] = mlx_xpm_file_to_image(intel->mlx_ptr,
			intel->texture_sud, w, h);
	if (!intel->textures[1])
		error_game(intel, "Error loading texture (Sud)");
	intel->textures[2] = mlx_xpm_file_to_image(intel->mlx_ptr,
			intel->texture_est, w, h);
	if (!intel->textures[2])
		error_game(intel, "Error loading texture (Est)");
	intel->textures[3] = mlx_xpm_file_to_image(intel->mlx_ptr,
			intel->texture_ouest, w, h);
	if (!intel->textures[3])
		error_game(intel, "Error loading texture (Ouest)");
}

void	load_textures(t_stock *intel)
{
	int	w;
	int	h;
	int	i;

	w = TEX_WIDTH;
	h = TEX_HEIGHT;
	get_path_img(intel, &w, &h);
	i = 0;
	while (i < NUM_TEXTURES)
	{
		if (intel->textures[i])
		{
			intel->texture_data[i] = (int *)mlx_get_data_addr(
					intel->textures[i], &intel->bpp,
					&intel->line_length, &intel->endian);
			if (!intel->texture_data[i])
				error_game(intel, "Error getting data address textures");
		}
		i++;
	}
	intel->tex_width = w;
	intel->tex_height = h;
}

int	get_texture_id(t_stock *intel)
{
	if (intel->side == 0)
	{
		if (intel->ray_dir_x > 0)
			return (2);
		else
			return (3);
	}
	else
	{
		if (intel->ray_dir_y > 0)
			return (1);
		else
			return (0);
	}
}

void	draw_texture_line(t_stock *intel, int x, int tex_id)
{
	t_tex			texs;
	unsigned int	*img;

	img = (unsigned int *)intel->img_addr;
	if (tex_id < 0 || tex_id >= NUM_TEXTURES
		|| !intel->texture_data[tex_id] || !img)
		return ;
	texs.tex_id = tex_id;
	texs.tex_x = intel->tex_x;
	texs.line_height = (int)(intel->screen_height / intel->perp_wall_dist);
	nrm_get_pcolor_in_texture(intel, img, texs, x);
}
