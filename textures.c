/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:36:46 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 23:41:57 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	load_textures(t_data *g)
{
	g->cub->textures.north = mlx_load_png(g->cub->textures.path_north);
	g->cub->textures.south = mlx_load_png(g->cub->textures.path_south);
	g->cub->textures.east = mlx_load_png(g->cub->textures.path_east);
	g->cub->textures.west = mlx_load_png(g->cub->textures.path_west);
	if (!g->cub->textures.north || !g->cub->textures.south
		|| !g->cub->textures.east || !g->cub->textures.west)
	{
		printf("Error: Failed to load textures\n");
		ft_clean(g);
	}
	g->cub->t_flag = 1;
}

mlx_texture_t	*get_wall_texture(t_data *g, int ray_index)
{
	if (g->rays[ray_index].is_vertical)
	{
		if (g->rays[ray_index].facing_right)
			return (g->cub->textures.east);
		else
			return (g->cub->textures.west);
	}
	else
	{
		if (g->rays[ray_index].facing_down)
			return (g->cub->textures.south);
		else
			return (g->cub->textures.north);
	}
}

int	get_texture_x(mlx_texture_t *texture, t_data *g, int ray_index)
{
	double	wall_x;
	int		texture_x;

	if (g->rays[ray_index].is_vertical)
		wall_x = g->rays[ray_index].intersaction_y;
	else
		wall_x = g->rays[ray_index].intersaction_x;
	wall_x = fmod(wall_x, TILE) / TILE;
	texture_x = (int)(wall_x * texture->width);
	if (texture_x < 0)
		texture_x = 0;
	if (texture_x >= (int)texture->width)
		texture_x = (int)texture->width - 1;
	return (texture_x);
}

int	get_texture_y(mlx_texture_t *texture, int y, int wall_height)
{
	int		texture_y;
	double	step;
	int		wall_top;

	wall_top = (WIN_H / 2) - (wall_height / 2);
	step = (double)texture->height / wall_height;
	texture_y = (int)((y - wall_top) * step);
	if (texture_y < 0)
		texture_y = 0;
	if (texture_y >= (int)texture->height)
		texture_y = (int)texture->height - 1;
	return (texture_y);
}

void	draw_textured_wall(t_data *g, int wall_top, int wall_bottom, int wall_h)
{
	mlx_texture_t	*texture;
	int				y;
	uint32_t		color;
	uint8_t			*pixel;

	texture = get_wall_texture(g, g->ray_index);
	g->cub->texture_x = get_texture_x(texture, g, g->ray_index);
	y = wall_top;
	while (y < wall_bottom)
	{
		g->cub->texture_y = get_texture_y(texture, y, wall_h);
		pixel = &texture->pixels[(g->cub->texture_y * \
			texture->width + g->cub->texture_x) * texture->bytes_per_pixel];
		if (texture->bytes_per_pixel == 4)
			color = (pixel[0] << 24) | (pixel[1] << 16) \
			| (pixel[2] << 8) | pixel[3];
		else if (texture->bytes_per_pixel == 3)
			color = (0xFF << 24) | (pixel[0] << 16) | \
			(pixel[1] << 8) | pixel[2];
		put_pixel(g, g->ray_index, y, color);
		y++;
	}
}
