/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movePlayer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:28:45 by ayameur           #+#    #+#             */
/*   Updated: 2025/11/12 11:45:42 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	update_position(t_data *g)
{
	int	new_x;
	int	new_y;

	new_x = g->player.new_player_x;
	new_y = g->player.new_player_y;
	if (g->player.map[new_y / TILE][(new_x + 8) / TILE] != '1'
		&& g->player.map[new_y / TILE][(new_x - 8) / TILE] != '1'
		&& g->player.map[(new_y + 8) / TILE][new_x / TILE] != '1'
		&& g->player.map[(new_y - 8) / TILE][new_x / TILE] != '1')
	{
		g->player.player_x = g->player.new_player_x;
		g->player.player_y = g->player.new_player_y;
	}
}

void	move_player(t_data *g, double angle_offset)
{
	double	angle_rad;

	angle_rad = (g->player.angle + angle_offset) * (PI / 180);
	g->player.new_player_x = g->player.player_x + cos(angle_rad) * PLAYER_SPEED;
	g->player.new_player_y = g->player.player_y + sin(angle_rad) * PLAYER_SPEED;
	update_position(g);
}

void	rotate_player(t_data *g, double dir)
{
	g->player.angle += dir * ROTATIONSPEED;
	if (g->player.angle < 0)
		g->player.angle += 360;
	if (g->player.angle >= 360)
		g->player.angle -= 360;
}

void	ft_clean(t_data *g)
{
	if (g->cub->textures.north)
		mlx_delete_texture(g->cub->textures.north);
	if (g->cub->textures.south)
		mlx_delete_texture(g->cub->textures.south);
	if (g->cub->textures.east)
		mlx_delete_texture(g->cub->textures.east);
	if (g->cub->textures.west)
		mlx_delete_texture(g->cub->textures.west);
	mlx_terminate(g->mlx_init);
	ft_malloc(0, FREE);
}

void	handle_key(mlx_key_data_t key, void *param)
{
	t_data	*g;

	g = (t_data *)param;
	if (key.action != MLX_PRESS && key.action != MLX_REPEAT)
		return ;
	if (key.key == MLX_KEY_ESCAPE)
		ft_clean(g);
	if (key.key == MLX_KEY_W)
		move_player(g, 0);
	if (key.key == MLX_KEY_S)
		move_player(g, 180);
	if (key.key == MLX_KEY_A)
		move_player(g, -90);
	if (key.key == MLX_KEY_D)
		move_player(g, 90);
	if (key.key == MLX_KEY_LEFT)
		rotate_player(g, -1);
	if (key.key == MLX_KEY_RIGHT)
		rotate_player(g, 1);
	draw_rays(g, NUM_OF_RAYS);
}
