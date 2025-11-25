/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   horizontal_inter.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 15:50:02 by ayameur           #+#    #+#             */
/*   Updated: 2025/11/11 21:54:17 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	normalize_angle(double angle)
{
	if (angle < 0)
		angle += 2 * PI;
	if (angle > 2 * PI)
		angle -= 2 * PI;
	return (angle);
}

void	set_ray_facing_h(t_rays *ray, double ray_angle)
{
	if (ray_angle > 0 && ray_angle < PI)
		ray->facing_down = 1;
	else
		ray->facing_up = 1;
	if (ray_angle < 0.5 * PI || ray_angle > 1.5 * PI)
		ray->facing_right = 1;
	else
		ray->facing_left = 1;
}

void	init_h_inter_vars(t_data *g, t_rays *ray, double angle, double *vals)
{
	vals[0] = floor(g->player.player_y / TILE) * TILE;
	if (ray->facing_down)
		vals[0] += TILE;
	vals[1] = g->player.player_x
		+ (vals[0] - g->player.player_y) / tan(angle);
	vals[3] = TILE;
	if (ray->facing_up)
		vals[3] = -TILE;
	vals[2] = vals[3] / tan(angle);
	if (ray->facing_left && vals[2] > 0)
		vals[2] *= -1;
	else if (ray->facing_right && vals[2] < 0)
		vals[2] *= -1;
}

int	check_h_wall_hit(t_data *g, t_rays *ray, double next_x, double next_y)
{
	int	map_x;
	int	map_y;

	map_x = (int)floor(next_x / TILE);
	map_y = (int)floor(next_y / TILE);
	if (ray->facing_up)
		map_y -= 1;
	if (map_x < 0 || map_x >= g->columns
		|| map_y < 0 || map_y >= g->rows)
		return (1);
	if (!g->player.map[map_y]
		|| map_x >= (int)ft_strlen(g->player.map[map_y]))
		return (1);
	if (g->player.map[map_y][map_x] == '1')
	{
		ray->horiz_hit_x = next_x;
		ray->horiz_hit_y = next_y;
		ray->horiz_hit_found = 1;
		return (1);
	}
	return (0);
}

void	horizontal_intersection(t_data *g, double ray_angle, int i)
{
	double	v[4];
	double	next_x;
	double	next_y;

	ray_angle = normalize_angle(ray_angle);
	set_ray_facing_h(&g->rays[i], ray_angle);
	init_h_inter_vars(g, &g->rays[i], ray_angle, v);
	next_x = v[1];
	next_y = v[0];
	while (next_x >= 0 && next_x <= g->windows_width
		&& next_y >= 0 && next_y <= g->windows_hight)
	{
		if (check_h_wall_hit(g, &g->rays[i], next_x, next_y))
			break ;
		next_x += v[2];
		next_y += v[3];
	}
}
