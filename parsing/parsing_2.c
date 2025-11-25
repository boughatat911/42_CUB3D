/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:36:14 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 23:42:52 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	resize_map(t_data *g)
{
	int	i;
	int	j;

	i = -1;
	while (g->cub->map[++i])
	{
		j = 0;
		g->cub->new_map[i] = ft_malloc((g->cub->width + 1) \
		* sizeof(char), MALLOC);
		while (g->cub->map[i][j])
		{
			if (g->cub->map[i][j] == ' ' || g->cub->map[i][j] == '\n')
				g->cub->new_map[i][j] = '1';
			else
				g->cub->new_map[i][j] = g->cub->map[i][j];
			j++;
		}
		while (j < g->cub->width)
		{
			g->cub->new_map[i][j] = '1';
			j++;
		}
		g->cub->new_map[i][j] = '\0';
	}
	g->cub->new_map[i] = NULL;
}

int	map_size(char	**map)
{
	int	i;
	int	j;
	int	max;

	i = 0;
	max = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
			j++;
		if (j > max)
			max = j;
		i++;
	}
	if (i > 29 || max > 39)
		return (1);
	return (0);
}

void	ft_parsing(t_data *g, char *av)
{
	int	i;

	i = 0;
	if (ft_strncmp(&av[ft_strlen(av)- 4], ".cub", 5))
	{
		write(2, "Invalid map name\n", 17);
		ft_malloc(0, FREE);
	}
	if (map_parsing(g->cub, av))
	{
		write(2, "Error parsing\n", 15);
		ft_malloc(0, FREE);
	}
	g->cub->map[g->cub->p_y][g->cub->p_x] = g->cub->p_char;
	while (g->cub->map[i])
		i++;
	g->cub->new_map = ft_malloc(sizeof(char *) * (i + 1), MALLOC);
	resize_map(g);
	if (map_size(g->cub->new_map))
	{
		write(2, "The map is too long\n", 21);
		ft_malloc(0, FREE);
	}
	check_png_path(g);
}
