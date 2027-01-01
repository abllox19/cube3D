/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 17:37:10 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/10 18:58:15 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	check_all_texture(t_stock *slack)
{
	if (slack->texture_bot == NULL)
		return (0);
	if (slack->texture_top == NULL)
		return (0);
	if (slack->texture_nord == NULL)
		return (0);
	if (slack->texture_est == NULL)
		return (0);
	if (slack->texture_ouest == NULL)
		return (0);
	if (slack->texture_sud == NULL)
		return (0);
	return (1);
}

int	d_t(char *slack)
{
	if (slack != NULL)
	{
		printf("doublon de texture !");
		exit(1);
	}
	return (1);
}

int	check_xpm(char *env, char *xpm, char *verif)
{
	int	i;

	i = 0;
	if (ft_strncmp(env, verif, 2) != 0)
		return (0);
	while (xpm[i])
		i++;
	i -= 5;
	if (xpm[i] == '.' && xpm[i +1] == 'x'
		&& xpm[i +2] == 'p' && xpm[i +3] == 'm')
		return (1);
	return (0);
}

void	save_texture(t_stock *slack, char *str)
{
	char	**split;

	split = ft_split(str, ' ');
	if (!split || !split[0] || !split[1])
	{
		ft_free_tab(split);
		return ;
	}
	if (check_xpm(split[0], split[1], "NO ") && d_t(slack->texture_nord))
		slack->texture_nord = ft_strdup(split[1]);
	else if (check_xpm(split[0], split[1], "SO ") && d_t(slack->texture_sud))
		slack->texture_sud = ft_strdup(split[1]);
	else if (check_xpm(split[0], split[1], "WE ") && d_t(slack->texture_ouest))
		slack->texture_ouest = ft_strdup(split[1]);
	else if (check_xpm(split[0], split[1], "EA ") && d_t(slack->texture_est))
		slack->texture_est = ft_strdup(split[1]);
	else if (ft_strncmp(split[0], "F ", 1) == 0 && d_t(slack->texture_bot))
		slack->texture_bot = ft_strdup(split[1]);
	else if (ft_strncmp(split[0], "C ", 1) == 0 && d_t(slack->texture_top))
		slack->texture_top = ft_strdup(split[1]);
	ft_free_tab(split);
}

int	is_texture(char *str, t_stock *slack)
{
	int	i;

	i = 0;
	if (check_all_texture(slack))
		return (0);
	slack->step_line++;
	while (str[i] == ' ')
		i++;
	save_texture(slack, &str[i]);
	return (1);
}
