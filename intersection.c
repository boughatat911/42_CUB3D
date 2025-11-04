/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 15:50:02 by ayameur           #+#    #+#             */
/*   Updated: 2025/10/27 18:44:44 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double normalizeAngle(double angle)
{
    // angle = fmod(angle, 2 * PI);
    // if (angle < 0)
    //     angle = 2 * PI + angle;
	if (angle < 0)
		angle += 2 * PI;
	if (angle > 2 * PI)
		angle -= 2 * PI;
    return angle;
}

void	horizental_intersection(t_data *g, double ray_angle, int rayIndex)
{
	double	x_intersection = 0;
	double	y_intersection = 0;
	
	double x_step = 0;
	double y_step = 0;
	
	double next_x = 0;
	double next_y = 0;
	
	// Reset direction flags
	// g->rays[rayIndex].facing_up = 0;
	// g->rays[rayIndex].facing_down = 0;
	// g->rays[rayIndex].facing_left = 0;
	// g->rays[rayIndex].facing_right = 0;
	
	ray_angle = normalizeAngle(ray_angle);
	// printf("normalize angle = %f\n", ray_angle);
	// g->rays[rayIndex].horiz_hit_found = 0;
	if (ray_angle > 0 && ray_angle < PI)
		g->rays[rayIndex].facing_down = 1;
	else
		g->rays[rayIndex].facing_up = 1;
	if (ray_angle < 0.5 * PI || ray_angle > 1.5 * PI)
		g->rays[rayIndex].facing_right = 1;
	else
		g->rays[rayIndex].facing_left = 1;
	y_intersection = floor(g->player.player_y / TILE) * TILE;
	if (g->rays[rayIndex].facing_down)
		y_intersection += TILE;
	if (g->rays[rayIndex].facing_up)
    	y_intersection -= 0.0001;
	x_intersection = g->player.player_x + (y_intersection - g->player.player_y) / tan(ray_angle);
	y_step = TILE;
	// if (ray_angle == 0 || ray_angle == PI)
    // 	x_step = TILE;
	// else
    // 	x_step = TILE / tan(ray_angle);
	if (g->rays[rayIndex].facing_up)
		y_step = -TILE;
	else
		y_step = TILE;
	x_step = y_step / tan(ray_angle);
	if (g->rays[rayIndex].facing_left && x_step > 0)
		x_step *= -1;
	else if (g->rays[rayIndex].facing_right && x_step < 0)
		x_step *= -1;
	next_x = x_intersection;
	next_y = y_intersection;
	// printf("=======================H-RAY %d=========================\n", rayIndex);
	// // printf("y intersection; %f\n", y_intersection);
	// // printf("x intersection; %f\n", x_intersection);
	// printf("H -- x_inter: %f\n", next_x);
	// printf("H -- y_inter: %f\n", next_y);
	// printf("H -- x_step: %f\n", x_step);
	// printf("H -- y_step: %f\n", y_step);
	// printf("================================================\n");
	while (next_x >= 0 && next_x <= g->windows_width && next_y >= 0 && next_y <= g->windows_hight)
	{
		double	map_x = next_x / TILE;
		double	map_y = next_y / TILE;
		// Original code - inconsistent casting caused buffer overflow
		// if ((int)map_x < 0 || (int)map_x >= g->columns || (int)map_y < 0 || (int)map_y >= g->rows)
		
		// Fixed: Use floor() consistently for bounds check and array access
		// int		map_x_int = (int)floor(map_x);
		// int		map_y_int = (int)floor(map_y);
		
		if ((int)floor(map_x) < 0 || (int)floor(map_x) >= g->columns || (int)floor(map_y) < 0 || (int)floor(map_y) >= g->rows)
		{
			// printf("horizontal limit reached");
			break;
		}
		// Additional safety check: verify the actual string length (some rows may be shorter than g->columns)
		if (!g->player.map[(int)floor(map_y)] || (int)floor(map_x) >= (int)ft_strlen(g->player.map[(int)floor(map_y)]))
		{
			break;
		}
		// Original code - could cause buffer overflow due to inconsistent casting
		// if (g->player.map[(int) floor (map_y)][(int) floor(map_x)] == '1')
		if (g->player.map[(int)floor(map_y)][(int)floor(map_x)] == '1')
        {
			g->rays[rayIndex].horiz_hit_x = next_x;
            g->rays[rayIndex].horiz_hit_y = next_y;
            g->rays[rayIndex].horiz_hit_found = 1;
			// printf("horizontal inter found: (%f | %f)\n", next_x, next_y);
            break;
        }
		else
		{
			next_x += x_step;
			next_y += y_step;
		}
	}
}
void	vertical_intersection(t_data *g, double ray_angle, int rayIndex)
{
	double	x_intersection = 0;
	double	y_intersection = 0;
	double	x_step_v = 0;
	double	y_step_v = 0;
	double next_x = 0;
	double next_y = 0;

	ray_angle = normalizeAngle(ray_angle);
	x_intersection = floor(g->player.player_x / TILE) * TILE;
	// printf("x_intersectiom = %f\n", x_intersection);
	if (g->rays[rayIndex].facing_right)
		x_intersection += TILE;
	else
		x_intersection -= 0.0001;
	// if (rayIndex == 30) {
	// 	printf("*********************************************************\n");
	// 	printf("player x = %d | player y = %d\n", g->player.player_x, g->player.player_y);
	// 	printf("x inter = %f\n", x_intersection);
	// 	printf("player y + (x inter - player x) * tan(rayAngle)\n");
	// 	printf("%d + (%f - %d) * tan(%f)\n", g->player.player_y, x_intersection, g->player.player_x, ray_angle);
	// 	printf("*********************************************************\n");
	// }
	y_intersection = g->player.player_y + (x_intersection - g->player.player_x) * tan(ray_angle);
	x_step_v = TILE;
	if (g->rays[rayIndex].facing_left)
		x_step_v *= -1;
	else
		x_step_v *= 1;
	
	y_step_v = x_step_v * tan(ray_angle);
	// if (ray_angle == PI/2 || ray_angle == 1.5 * PI)
    // 	y_step_v = TILE;
	// else
    // 	y_step_v = TILE * tan(ray_angle);
	if (g->rays[rayIndex].facing_up && y_step_v > 0)
		y_step_v *= -1;
	else if (g->rays[rayIndex].facing_down && y_step_v < 0)
		y_step_v *= -1;
	next_x = x_intersection;
	next_y = y_intersection;
	// printf("V -- x_inter: %f\n", next_x);
	// printf("V -- y_inter: %f\n", next_y);
	// printf("V -- x_step: %f\n", x_step_v);
	// printf("V -- y_step: %f\n", y_step_v);
	// printf("=======================V-RAY %d=========================\n", rayIndex);
	// printf("y intersection; %f\n", y_intersection);
	// printf("x intersection; %f\n", x_intersection);
	// printf("H -- x_inter: %f\n", next_x);
	// printf("H -- y_inter: %f\n", next_y);
	// printf("H -- x_step: %f\n", x_step_v);
	// printf("H -- y_step: %f\n", y_step_v);
	// printf("================================================\n");
	while (next_x >= 0 && next_x <= g->windows_width && next_y >= 0 && next_y <= g->windows_hight)
	{
		double map_x = next_x / TILE;
		double map_y = next_y / TILE;
			
		// if (g->rays[rayIndex].facing_left)
		// 	map_x = (int)((next_x - 1) / TILE);
		// else
		// 	map_x = (int)(next_x / TILE);
		// map_x = next_x;
		// if (g->rays[rayIndex].facing_left)
		// 	map_y = next_y - TILE;
		// map_y = next_y ;
		// Original code - inconsistent casting caused buffer overflow
		// if ((int)map_x < 0 || (int)map_x >= g->columns || (int)map_y < 0 || (int)map_y >= g->rows)
		
		// Fixed: Use floor() consistently for bounds check and array access
		int	map_x_int = (int)floor(map_x);
		int	map_y_int = (int)floor(map_y);
		
		if (map_x_int < 0 || map_x_int >= g->columns || map_y_int < 0 || map_y_int >= g->rows)
		{
			// printf("vertical limit reached");
			break;
		}
		// Additional safety check: verify the actual string length (some rows may be shorter than g->columns)
		if (!g->player.map[map_y_int] || map_x_int >= (int)ft_strlen(g->player.map[map_y_int]))
		{
			break;
		}
		// Original code - could cause buffer overflow due to inconsistent casting
		// if (g->player.map[(int)floor(map_y)][(int) floor(map_x)] == '1')
		if (g->player.map[map_y_int][map_x_int] == '1')
		{
			g->rays[rayIndex].vert_hit_x = next_x;
			g->rays[rayIndex].vert_hit_y = next_y;
			g->rays[rayIndex].vert_hit_found = 1;
			// printf("vertical inter found: (%f | %f)\n", next_x, next_y);
			break;
		}
		else
		{
			next_x += x_step_v;
			next_y += y_step_v;
		}
	}
}
