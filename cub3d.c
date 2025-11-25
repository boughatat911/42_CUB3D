/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 21:32:37 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 22:15:09 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	find_player(t_data *g)
{
	int		x;
	int		y;
	char	c;

	c = g->cub->p_char;
	y = 0;
	while (g->player.map[y])
	{
		x = 0;
		while (g->player.map[y][x])
		{
			if (g->player.map[y][x] == c)
			{
				g->player.player_x = x * TILE + TILE / 2;
				g->player.player_y = y * TILE + TILE / 2;
				return ;
			}
			x++;
		}
		y++;
	}
}

void	put_pixel(t_data *g, int x, int y, int color)
{
	if (x < 0 || y < 0 || x >= g->windows_width || y >= g->windows_hight)
		return ;
	mlx_put_pixel(g->img, x, y, color);
}

void	map_width_hight(t_data *g)
{
	int	y;
	int	len;

	y = 0;
	g->columns = 0;
	g->rows = 0;
	while (g->player.map[y])
	{
		len = ft_strlen(g->player.map[y]);
		if (len > g->columns)
			g->columns = len;
		g->rows++;
		y++;
	}
}

void	init_single_ray(t_data *g, int index)
{
	g->rays[index].facing_down = 0;
	g->rays[index].facing_up = 0;
	g->rays[index].facing_right = 0;
	g->rays[index].facing_left = 0;
	g->rays[index].ray_angle = 0;
	g->rays[index].horiz_hit_x = 0;
	g->rays[index].horiz_hit_y = 0;
	g->rays[index].vert_hit_x = 0;
	g->rays[index].vert_hit_y = 0;
	g->rays[index].vert_hit_found = 0;
	g->rays[index].horiz_hit_found = 0;
}

int	main(int ac, char **av)
{	
	t_data	g;

	if (ac != 2)
		return (write(2, "Error\n", 6));
	g.cub = ft_malloc(sizeof(t_cub3D), MALLOC);
	ft_bzero(g.cub, sizeof(t_cub3D));
	ft_parsing(&g, av[1]);
	g.player.angle = player_angle(g.cub->p_char);
	g.player.map = g.cub->map;
	find_player(&g);
	map_width_hight(&g);
	g.windows_width = WIN_W;
	g.windows_hight = WIN_H;
	g.mlx_init = mlx_init(g.windows_width, g.windows_hight, "cub3d", false);
	g.img = mlx_new_image(g.mlx_init, g.windows_width, g.windows_hight);
	if (!g.mlx_init || !g.img)
		ft_clean(&g);
	mlx_image_to_window(g.mlx_init, g.img, 0, 0);
	load_textures(&g);
	draw_rays(&g, NUM_OF_RAYS);
	mlx_key_hook(g.mlx_init, handle_key, &g);
	mlx_loop(g.mlx_init);
	ft_clean(&g);
	mlx_terminate(g.mlx_init);
}
