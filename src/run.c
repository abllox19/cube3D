/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 19:49:46 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:19:36 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	swap(int *a, int *b)
{
	*a = *a ^ *b;
	*b = *a ^ *b;
	*a = *a ^ *b;
}

int	key_pressed(int keycode, t_stock *intel)
{
	if (keycode == 119)
		intel->key_w = 1;
	else if (keycode == 115)
		intel->key_s = 1;
	else if (keycode == 97)
		intel->key_a = 1;
	else if (keycode == 100)
		intel->key_d = 1;
	else if (keycode == 65363)
		intel->key_left = 1;
	else if (keycode == 65361)
		intel->key_right = 1;
	else if (keycode == 65307)
		esc_window(intel);
	return (0);
}

int	key_release(int keycode, t_stock *intel)
{
	if (keycode == 119)
		intel->key_w = 0;
	else if (keycode == 115)
		intel->key_s = 0;
	else if (keycode == 97)
		intel->key_a = 0;
	else if (keycode == 100)
		intel->key_d = 0;
	else if (keycode == 65363)
		intel->key_left = 0;
	else if (keycode == 65361)
		intel->key_right = 0;
	return (0);
}

void	settings(t_stock *intel)
{
	intel->collision_margin = 0.1;
	intel->screen_width = 640;
	intel->screen_height = 500;
	intel->move_speed = 0.006;
	intel->rot_speed = 0.006;
}

void	run(t_stock *intel)
{
	settings(intel);
	intel->mlx_ptr = mlx_init();
	intel->win_ptr = mlx_new_window(intel->mlx_ptr,
			intel->screen_width, intel->screen_height, "cub3d");
	intel->ciel_color = is_valid_rgb(intel, intel->texture_top);
	intel->floor_color = is_valid_rgb(intel, intel->texture_bot);
	swap(&(intel->size_array_row), &(intel->size_array_col));
	intel->img = mlx_new_image(intel->mlx_ptr,
			intel->screen_width, intel->screen_height);
	intel->img_addr = mlx_get_data_addr(intel->img,
			&intel->bpp, &intel->line_length, &intel->endian);
	load_textures(intel);
	find_player(intel);
	mlx_hook(intel->win_ptr, 2, 1L << 0, key_pressed, intel);
	mlx_hook(intel->win_ptr, 3, 1L << 1, key_release, intel);
	mlx_loop_hook(intel->mlx_ptr, update, intel);
	mlx_hook(intel->win_ptr, 17, 0, esc_window, intel);
	mlx_loop(intel->mlx_ptr);
}
