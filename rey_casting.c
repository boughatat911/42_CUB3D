/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rey_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 21:46:22 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 21:54:07 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	distance_between_points(double x1, double y1, double x2, double y2)
{
	return (sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
}

void	calc_ray_distances(t_data *g, int i, double *horiz, double *vert)
{
	if (g->rays[i].horiz_hit_found)
		*horiz = distance_between_points(g->player.player_x,
				g->player.player_y,
				g->rays[i].horiz_hit_x,
				g->rays[i].horiz_hit_y);
	else
		*horiz = INT_MAX;
	if (g->rays[i].vert_hit_found)
		*vert = distance_between_points(g->player.player_x,
				g->player.player_y,
				g->rays[i].vert_hit_x,
				g->rays[i].vert_hit_y);
	else
		*vert = INT_MAX;
}

void	set_ray_result(t_data *g, double horiz, double vert, int i)
{
	if (vert < horiz)
	{
		g->rays[i].distance = vert;
		g->rays[i].intersaction_x = g->rays[i].vert_hit_x;
		g->rays[i].intersaction_y = g->rays[i].vert_hit_y;
		g->rays[i].is_vertical = 1;
	}
	else
	{
		g->rays[i].distance = horiz;
		g->rays[i].intersaction_x = g->rays[i].horiz_hit_x;
		g->rays[i].intersaction_y = g->rays[i].horiz_hit_y;
		g->rays[i].is_vertical = 0;
	}
}

void	cast_rays(t_data *g, double ray_angle, int index)
{
	double	horiz_distance;
	double	vert_distance;

	init_single_ray(g, index);
	horizontal_intersection(g, ray_angle, index);
	vertical_intersection(g, ray_angle, index);
	calc_ray_distances(g, index, &horiz_distance, &vert_distance);
	set_ray_result(g, horiz_distance, vert_distance, index);
	g->rays[index].ray_angle = ray_angle;
	g->rays[index].distance = g->rays[index].distance
		* cos(ray_angle - (g->player.angle * PI / 180));
}

void	draw_rays(t_data *g, int num_rays)
{
	double	start_angle;
	double	step_angle;
	int		i;

	i = 0;
	start_angle = normalize_angle(((g->player.angle - (FOV / 2)) * (PI / 180)));
	step_angle = (FOV * (PI / 180)) / num_rays;
	while (i < num_rays)
	{
		cast_rays(g, start_angle, i);
		start_angle += step_angle;
		i++;
	}
	draw_walls(g);
}
