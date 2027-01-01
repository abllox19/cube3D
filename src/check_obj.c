/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_obj.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/13 13:58:39 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/18 19:46:19 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	check_lettre(char **map, int len, char *lettre)
{
	int		a;
	int		b;
	int		cont;
	char	c;

	cont = 0;
	a = 0;
	b = 0;
	while (a < len)
	{
		b = 0;
		while (map[a][b])
		{
			c = map[a][b];
			if (c == lettre[0] || c == lettre[1] || c == lettre[2]
				|| c == lettre[3])
				cont += 1;
			b++;
		}
		a++;
	}
	return (cont);
}

int	check_lettre_plus(char **map, int len)
{
	int		a;
	int		b;
	char	c;

	a = 0;
	while (a < len)
	{
		b = 0;
		while (map[a][b])
		{
			c = map[a][b];
			if (c != '1' && c != 'C' && c != 'W'
				&& c != 'S' && c != 'N' && c != ' ' && c != '\t'
				&& c != 'E' && c != '0' && c != '\n')
				return (0);
			b++;
		}
		a++;
	}
	return (1);
}

int	check_acces(char **map, int a, int b, int len)
{
	int	line_len;

	if (a <= 0 || a >= len - 1 || b == 0 || strlen(map[a + 1]) < (size_t)b)
		return (1);
	line_len = strlen(map[a]);
	if (b <= 0 || b >= line_len - 1)
		return (0);
	if (!map[a + 1] || strlen(map[a + 1]) < (size_t)b || map[a + 1][b] == ' ')
		return (1);
	if (!map[a - 1] || strlen(map[a - 1]) < (size_t)b || map[a - 1][b] == ' ')
		return (1);
	if (map[a][b + 1] == ' ' || map[a][b + 1] == '\n')
		return (1);
	if (map[a][b - 1] == ' ')
		return (1);
	return (0);
}

int	find_obj(char **map, int obj, int len)
{
	int	a;
	int	b;

	a = 0;
	while (map[a])
	{
		b = 0;
		while (map[a][b])
		{
			if (map[a][b] == obj && check_acces(map, a, b, len))
				return (1);
			b++;
		}
		a++;
	}
	return (0);
}

void	check_dir(char **map, int a, int b)
{
	map[a][b] = 'x';
	if (map[a + 1] && strlen(map[a + 1]) > (size_t)b && map[a + 1][b] == '0')
		check_dir(map, a + 1, b);
	if (map[a - 1] && strlen(map[a - 1]) > (size_t)b && map[a - 1][b] == '0')
		check_dir(map, a - 1, b);
	if (map[a][b + 1] == '0')
		check_dir(map, a, b + 1);
	if (b != 0 && map[a][b - 1] && map[a][b - 1] == '0')
		check_dir(map, a, b - 1);
}
