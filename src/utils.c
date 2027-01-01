/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/13 11:55:52 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/03 16:42:06 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	ft_free_texture(t_stock *slack)
{
	if (slack->texture_bot)
		free(slack->texture_bot);
	if (slack->texture_top)
		free(slack->texture_top);
	if (slack->texture_nord)
		free(slack->texture_nord);
	if (slack->texture_sud)
		free(slack->texture_sud);
	if (slack->texture_est)
		free(slack->texture_est);
	if (slack->texture_ouest)
		free(slack->texture_ouest);
}

size_t	ft_count_words(char **map)
{
	size_t	count;

	count = 0;
	while (*map != NULL)
	{
		count++;
		map++;
	}
	return (count);
}

void	ft_free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	tab = NULL;
}

int	col_cmp(char **map, int obj)
{
	int	a;
	int	b;

	a = 0;
	while (map[a])
	{
		b = 0;
		while (map[a][b])
		{
			if (map[a][b] == obj)
				return (a);
			b++;
		}
		a++;
	}
	return (0);
}

int	line_cmp(char **map, int obj)
{
	int	a;
	int	b;

	a = 0;
	while (map[a])
	{
		b = 0;
		while (map[a][b])
		{
			if (map[a][b] == obj)
				return (b);
			b++;
		}
		a++;
	}
	return (0);
}
