/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movePlayer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayameur <ayameur@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 16:28:45 by ayameur           #+#    #+#             */
/*   Updated: 2025/10/15 17:38:44 by ayameur          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	update_position(t_data *g, double new_x, double new_y)
{
	int	map_x;
	int	map_y;

	map_x = (int)(new_x / TILE);
	map_y = (int)(new_y / TILE);
	if (g->player.map[map_y][map_x] != '1')
	{
		g->player.player_x = new_x;
		g->player.player_y = new_y;
	}
}

void	move_player(t_data *g, double angle_offset)
{
	double	angle_rad;
	double	new_x;
	double	new_y;

	angle_rad = (g->player.angle + angle_offset) * (PI / 180);
	new_x = g->player.player_x + cos(angle_rad) * PLAYER_SPEED;
	new_y = g->player.player_y + sin(angle_rad) * PLAYER_SPEED;
	update_position(g, new_x, new_y);
}

void	rotate_player(t_data *g, double dir)
{
	g->player.angle += dir * ROTATIONSPEED;
	if (g->player.angle < 0)
		g->player.angle += 360;
	if (g->player.angle > 360)
		g->player.angle -= 360;
}

void	handle_key(mlx_key_data_t key, void *param)
{
	t_data	*g;

	g = (t_data *)param;
	if (key.action != MLX_PRESS && key.action != MLX_REPEAT)
		return ;
	if (key.key == MLX_KEY_ESCAPE)
		exit(0);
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
	// render(g);
	draw_rays(g, NUM_OF_RAYS, FOV);
}
