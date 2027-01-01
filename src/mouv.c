/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/03 20:57:00 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/21 13:01:36 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	move_forward(t_stock *intel)
{
	double	nx;
	double	ny;

	nx = intel->posx + intel->dir_x
		* (intel->move_speed + intel->collision_margin);
	ny = intel->posy + intel->dir_y
		* (intel->move_speed + intel->collision_margin);
	if (intel->map[(int)(intel->posy)][(int)(nx)] != '1')
		intel->posx += intel->dir_x * intel->move_speed;
	if (intel->map[(int)(ny)][(int)(intel->posx)] != '1')
		intel->posy += intel->dir_y * intel->move_speed;
}

void	move_backward(t_stock *intel)
{
	double	nx;
	double	ny;

	nx = intel->posx - intel->dir_x
		* (intel->move_speed + intel->collision_margin);
	ny = intel->posy - intel->dir_y
		* (intel->move_speed + intel->collision_margin);
	nx = intel->posx - intel->dir_x
		* (intel->move_speed + intel->collision_margin);
	ny = intel->posy - intel->dir_y
		* (intel->move_speed + intel->collision_margin);
	if (intel->map[(int)(intel->posy)][(int)(nx)] != '1')
		intel->posx -= intel->dir_x * intel->move_speed;
	if (intel->map[(int)(ny)][(int)(intel->posx)] != '1')
		intel->posy -= intel->dir_y * intel->move_speed;
}

void	move_left(t_stock *intel)
{
	double	next_x;
	double	next_y;
	int		sign_x;
	int		sign_y;

	next_x = intel->posx - intel->plane_x * intel->move_speed;
	next_y = intel->posy - intel->plane_y * intel->move_speed;
	if (intel->plane_x > 0)
		sign_x = -1;
	else
		sign_x = 1;
	if (intel->plane_y > 0)
		sign_y = -1;
	else
		sign_y = 1;
	if (intel->map[(int)(intel->posy)][(int)(next_x + sign_x
		* intel->collision_margin)] != '1')
		intel->posx = next_x;
	if (intel->map[(int)(next_y + sign_y
			* intel->collision_margin)][(int)(intel->posx)] != '1')
		intel->posy = next_y;
}

void	move_right(t_stock *intel)
{
	double	next_x;
	double	next_y;
	int		sign_x;
	int		sign_y;

	next_x = intel->posx + intel->plane_x * intel->move_speed;
	next_y = intel->posy + intel->plane_y * intel->move_speed;
	if (intel->plane_x > 0)
		sign_x = 1;
	else
		sign_x = -1;
	if (intel->plane_y > 0)
		sign_y = 1;
	else
		sign_y = -1;
	if (intel->map[(int)(intel->posy)][(int)(next_x + sign_x
		* intel->collision_margin)] != '1')
		intel->posx = next_x;
	if (intel->map[(int)(next_y + sign_y
			* intel->collision_margin)][(int)(intel->posx)] != '1')
		intel->posy = next_y;
}

void	rotate_left(t_stock *intel)
{
	double	old_dir_x;
	double	old_plane_x;
	double	rs;

	old_dir_x = intel->dir_x;
	old_plane_x = intel->plane_x;
	rs = intel->rot_speed;
	intel->dir_x = intel->dir_x * cos(rs) - intel->dir_y * sin(rs);
	intel->dir_y = old_dir_x * sin(rs) + intel->dir_y * cos(rs);
	intel->plane_x = intel->plane_x * cos(rs) - intel->plane_y * sin(rs);
	intel->plane_y = old_plane_x * sin(rs) + intel->plane_y * cos(rs);
}
