/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/07 18:50:21 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/23 18:19:54 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	init_map(char *av, t_stock *slack)
{
	int		len;
	int		fd;

	fd = open(av, O_RDONLY);
	if (fd < 0)
		exit(1);
	len = cont_line(fd, slack);
	close(fd);
	fd = open(av, O_RDONLY);
	if (fd < 0)
		exit(1);
	fd = return_fd(fd, slack->step_line);
	get_next_line(-1);
	slack->map = test_map(len, fd);
	if (!slack->map)
	{
		close(fd);
		exit(1);
	}
	slack->map[len] = NULL;
	close(fd);
}

void	replace_space(t_stock *slack, int len)
{
	int	a;
	int	b;

	a = 0;
	while (a < len)
	{
		b = 0;
		while (slack->map[a][b])
		{
			if (slack->map[a][b] == ' ' || slack->map[a][b] == '\n')
			{
				slack->vue = slack->map[a][b];
				slack->map[a][b] = '1';
			}
			b++;
		}
		a++;
	}
	return ;
}

char	*remplit_ligne(const char *s1, size_t len)
{
	char	*join;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!s1)
		return (NULL);
	join = (char *)malloc(len + 2);
	if (!join)
		return (NULL);
	while (s1[i] != '\0' && j < len)
		join[j++] = s1[i++];
	while (j < len)
		join[j++] = '1';
	join[j++] = '\n';
	join[j] = '\0';
	return (join);
}

void	rectangle(t_stock *slack, int len)
{
	int		i;
	char	*new_line;

	i = 0;
	slack->size_array_row = 0;
	while (i < len)
	{
		if (slack->size_array_row < (int)strlen(slack->map[i]))
			slack->size_array_row = strlen(slack->map[i]);
		i++;
	}
	i = 0;
	while (i < len)
	{
		new_line = remplit_ligne(slack->map[i], slack->size_array_row);
		if (!new_line)
			return ;
		free(slack->map[i]);
		slack->map[i] = new_line;
		i++;
	}
}

int	strlen_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
		i++;
	return (i);
}
