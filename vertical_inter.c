/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vertical_inter.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 16:15:28 by ayameur           #+#    #+#             */
/*   Updated: 2025/11/11 21:54:07 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_v_inter_vars(t_data *g, t_rays *ray, double angle, double *v)
{
	v[0] = floor(g->player.player_x / TILE) * TILE;
	if (ray->facing_right)
		v[0] += TILE;
	v[1] = g->player.player_y
		+ (v[0] - g->player.player_x) * tan(angle);
	if (ray->facing_left)
		v[2] = -TILE;
	else
		v[2] = TILE;
	v[3] = v[2] * tan(angle);
	if (ray->facing_up && v[3] > 0)
		v[3] *= -1;
	else if (ray->facing_down && v[3] < 0)
		v[3] *= -1;
}

int	check_v_wall_hit(t_data *g, t_rays *ray, double next_x, double next_y)
{
	int	map_x;
	int	map_y;

	map_x = (int)floor(next_x / TILE);
	map_y = (int)floor(next_y / TILE);
	if (ray->facing_left)
		map_x -= 1;
	if (map_x < 0 || map_x >= g->columns
		|| map_y < 0 || map_y >= g->rows)
		return (1);
	if (!g->player.map[map_y]
		|| map_x >= (int)ft_strlen(g->player.map[map_y]))
		return (1);
	if (g->player.map[map_y][map_x] == '1')
	{
		ray->vert_hit_x = next_x;
		ray->vert_hit_y = next_y;
		ray->vert_hit_found = 1;
		return (1);
	}
	return (0);
}

void	vertical_intersection(t_data *g, double ray_angle, int i)
{
	double	v[4];
	double	next_x;
	double	next_y;

	ray_angle = normalize_angle(ray_angle);
	init_v_inter_vars(g, &g->rays[i], ray_angle, v);
	next_x = v[0];
	next_y = v[1];
	while (next_x >= 0 && next_x <= g->windows_width
		&& next_y >= 0 && next_y <= g->windows_hight)
	{
		if (check_v_wall_hit(g, &g->rays[i], next_x, next_y))
			break ;
		next_x += v[2];
		next_y += v[3];
	}
}
