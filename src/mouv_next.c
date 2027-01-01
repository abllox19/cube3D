/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouv_next.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 13:01:16 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:01:21 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	rotate_right(t_stock *intel)
{
	double	old_dir_x;
	double	old_plane_x;
	double	rs;

	old_dir_x = intel->dir_x;
	old_plane_x = intel->plane_x;
	rs = -intel->rot_speed;
	intel->dir_x = intel->dir_x * cos(rs) - intel->dir_y * sin(rs);
	intel->dir_y = old_dir_x * sin(rs) + intel->dir_y * cos(rs);
	intel->plane_x = intel->plane_x * cos(rs) - intel->plane_y * sin(rs);
	intel->plane_y = old_plane_x * sin(rs) + intel->plane_y * cos(rs);
}

int	update(t_stock *intel)
{
	if (intel->key_w)
		move_forward(intel);
	if (intel->key_s)
		move_backward(intel);
	if (intel->key_a)
		move_left(intel);
	if (intel->key_d)
		move_right(intel);
	if (intel->key_left)
		rotate_left(intel);
	if (intel->key_right)
		rotate_right(intel);
	mlx_destroy_image(intel->mlx_ptr, intel->img);
	intel->img = mlx_new_image(intel->mlx_ptr, intel->screen_width,
			intel->screen_height);
	if (intel->img == NULL)
		error_game(intel, "Error allocation new image");
	intel->img_addr = mlx_get_data_addr(intel->img, &intel->bpp,
			&intel->line_length, &intel->endian);
	if (intel->img_addr == NULL)
		error_game(intel, "Error allocation image adresse");
	raycasting(intel);
	mlx_put_image_to_window(intel->mlx_ptr, intel->win_ptr, intel->img, 0, 0);
	return (0);
}
