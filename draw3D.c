/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw3D.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 14:12:03 by ayameur           #+#    #+#             */
/*   Updated: 2025/11/11 21:53:01 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

uint32_t	rgb_to_hex_int(uint8_t r, uint8_t g, uint8_t b)
{
	return (((uint32_t)r << 24) | ((uint32_t)g << 16)
		| ((uint32_t)b << 8) | 0xFF);
}

static void	draw_ceiling(t_data *g, int i, int wall_top)
{
	int	y;

	y = 0;
	while (y < wall_top)
	{
		put_pixel(g, i, y++,
			rgb_to_hex_int(g->cub->textures.f[0],
				g->cub->textures.f[1],
				g->cub->textures.f[2]));
	}
}

static void	draw_floor(t_data *g, int i, int wall_bottom)
{
	int	y;

	y = wall_bottom;
	while (y < WIN_H)
	{
		put_pixel(g, i, y++,
			rgb_to_hex_int(g->cub->textures.c[0],
				g->cub->textures.c[1],
				g->cub->textures.c[2]));
	}
}

static void	draw_single_wall(t_data *g, int i, double dist_proj_plane)
{
	double	projected_height;
	int		wall_height;
	int		wall_top;
	int		wall_bottom;

	projected_height = (TILE / g->rays[i].distance) * dist_proj_plane;
	wall_height = (int)projected_height;
	wall_top = (WIN_H / 2) - (wall_height / 2);
	if (wall_top < 0)
		wall_top = 0;
	wall_bottom = (WIN_H / 2) + (wall_height / 2);
	if (wall_bottom > WIN_H)
		wall_bottom = WIN_H;
	draw_ceiling(g, i, wall_top);
	g->ray_index = i;
	draw_textured_wall(g, wall_top, wall_bottom, wall_height);
	draw_floor(g, i, wall_bottom);
}

void	draw_walls(t_data *g)
{
	double	dist_proj_plane;
	int		i;

	i = 0;
	dist_proj_plane = (g->windows_width / 2)
		/ tan((FOV * (PI / 180)) / 2);
	while (i < NUM_OF_RAYS)
	{
		draw_single_wall(g, i, dist_proj_plane);
		i++;
	}
}
