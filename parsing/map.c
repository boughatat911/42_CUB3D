/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:36:19 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 09:48:24 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	fille_map(t_cub3D *cub, int height)
{
	int	y;
	int	len;
	int	x;

	cub->width = get_max_width(cub->t_map);
	y = 0;
	cub->map = ft_malloc(sizeof(char *) * (height + 1), MALLOC);
	while (y < height)
	{
		len = ft_strlen(cub->t_map[y]);
		cub->map[y] = ft_malloc(len + 1, MALLOC);
		x = 0;
		while (x < len)
		{
			if (pl_pos(cub, y, x))
				return (1);
			x++;
		}
		cub->map[y++][x] = '\0';
	}
	cub->map[height] = NULL;
	if (cub->flag != 1 || map_check(cub->map))
		return (1);
	return (0);
}

int	get_max_width(char **lines)
{
	int	max;
	int	i;
	int	len;

	max = 0;
	i = 0;
	while (lines && lines[i])
	{
		len = ft_strlen(lines[i]);
		if (len > max)
			max = len;
		i++;
	}
	return (max);
}

int	map_chek_2(char **map, int j, int width, int height)
{
	int		i;
	char	c;

	i = 0;
	while (i < width)
	{
		c = map[j][i];
		if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
		{
			if (j == 0 || !map[j - 1] || i >= (int)ft_strlen(map[j - 1])
				|| !ft_strchr("01NSEW", map[j - 1][i]))
				return (1);
			if (j == height - 1 || !map[j + 1]
				|| i >= (int)ft_strlen(map[j + 1])
				|| !ft_strchr("01NSEW", map[j + 1][i]))
				return (1);
			if (i == 0 || !ft_strchr("01NSEW", map[j][i - 1]))
				return (1);
			if (i == width - 1 || !ft_strchr("01NSEW", map[j][i + 1]))
				return (1);
		}
		i++;
	}
	return (0);
}

int	map_check(char **map)
{
	int	j;
	int	height;
	int	width;

	if (!map || !*map)
		return (1);
	height = 0;
	while (map[height])
		height++;
	if (height == 0)
		return (1);
	j = 0;
	while (j < height)
	{
		width = 0;
		while (map[j] && map[j][width])
			width++;
		if (map_chek_2(map, j, width, height))
			return (1);
		j++;
	}
	return (0);
}

int	pl_pos(t_cub3D *cub, int y, int x)
{
	if (cub->t_map[y][x] != '\n')
	{
		cub->map[y][x] = cub->t_map[y][x];
		if (ft_strchr("NSEW", cub->t_map[y][x]))
			player_position(cub, cub->t_map[y][x], x, y);
		else if (!ft_strchr("NSEW01 ", cub->t_map[y][x]))
			return (1);
	}
	else
		cub->map[y][x] = ' ';
	return (0);
}
