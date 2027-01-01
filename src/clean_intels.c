/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_intels.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 17:26:01 by idioumas          #+#    #+#             */
/*   Updated: 2025/06/21 13:02:44 by idioumas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	ft_putstr_fd_endl(char *s, int fd)
{
	int	i;

	i = 0;
	while (s[i])
	{
		ft_putchar_fd(s[i], fd);
		i++;
	}
	write(fd, "\n", 1);
}

void	free_textures(t_stock *intel)
{
	free(intel->texture_ouest);
	free(intel->texture_est);
	free(intel->texture_sud);
	free(intel->texture_nord);
	free(intel->texture_top);
	free(intel->texture_bot);
}

int	esc_window(t_stock *intel)
{
	int	i;

	i = 0;
	while (i < NUM_TEXTURES)
	{
		if (intel->textures[i])
			mlx_destroy_image(intel->mlx_ptr, intel->textures[i]);
		i++;
	}
	mlx_destroy_image(intel->mlx_ptr, intel->img);
	free_textures(intel);
	if (intel->win_ptr)
		mlx_destroy_window(intel->mlx_ptr, intel->win_ptr);
	mlx_destroy_display(intel->mlx_ptr);
	free_map(intel->map);
	free(intel->mlx_ptr);
	free(intel);
	exit(1);
	return (0);
}

int	error_game(t_stock *intel, char *error)
{
	int	i;

	i = 0;
	while (i < NUM_TEXTURES)
	{
		if (intel->textures[i])
			mlx_destroy_image(intel->mlx_ptr, intel->textures[i]);
		i++;
	}
	if (intel->img)
		mlx_destroy_image(intel->mlx_ptr, intel->img);
	free_textures(intel);
	if (intel->win_ptr)
		mlx_destroy_window(intel->mlx_ptr, intel->win_ptr);
	mlx_destroy_display(intel->mlx_ptr);
	free_map(intel->map);
	free(intel->mlx_ptr);
	free(intel);
	if (error)
		ft_putstr_fd_endl(error, 2);
	exit(1);
	return (0);
}
