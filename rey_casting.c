#include "cub3d.h"

void	dda(t_data *game, int x0, int y0, int x1, int y1, int color)
{
	// int dx, dy, p, x, y;
	// printf("x0 : %d\n", x0);
	// printf("x1 : %d\n", x1);
	// printf("y0 ; %d\n", y0);
	// printf("y1 : %d\n", y1);
    // dx = x1 - x0;
    // dy = y1 - y0;

    // x = x0;
    // y = y0;

    // p = 2 * dy - dx;

    // // putpixel(x, y, WHITE);
	// put_pixel(game, &game->img, (int)(x), (int)(y), color);

    // for (int i = 0; i < dx; i++) {
    //     if (p >= 0) {
    //         y++;
    //         p = p + 2 * dy - 2 * dx;
    //     } else {
    //         p = p + 2 * dy;
    //     }
    //     x++;
    //     // putpixel(x, y, WHITE);
	// 	put_pixel(game, &game->img, (int)(x), (int)(y), color);
    // }
	int		distance_x;
	int		distance_y;
	float	x_increment;
	float	y_increment;
	float	x;
	float	y;
	int		steps;
	int		i;

	distance_x = x1 - x0;
	distance_y = y1 - y0;
	if (abs(distance_x) > abs(distance_y))
		steps = abs(distance_x);
	else
		steps = abs(distance_y);
	x_increment = distance_x / (float)steps;
	y_increment = distance_y / (float)steps;
	x = x0;
	y = y0;
	i = 0;
	while (i <= steps)
	{
		put_pixel(game, &game->img, (int)(x), (int)(y), color);
		x += x_increment;
		y += y_increment;
		i++;
	}
}

// void drawLine(int x1, int y1, int x2, int y2) {
//     int dx, dy, p, x, y;

//     dx = x2 - x1;
//     dy = y2 - y1;

//     x = x1;
//     y = y1;

//     p = 2 * dy - dx;

//     putpixel(x, y, WHITE);

//     for (int i = 0; i < dx; i++) {
//         if (p >= 0) {
//             y++;
//             p = p + 2 * dy - 2 * dx;
//         } else {
//             p = p + 2 * dy;
//         }
//         x++;
//         putpixel(x, y, WHITE);
//     }
// }


// void	store_distance_rays(t_data *g, double distance, double hit_x, double hit_y, int index)
// {
// 	// double	dis_x;
// 	// double	dis_y;
// 	// double	distance;

// 	// dis_x = hit_x - g->player.player_x;
// 	// dis_y = hit_y - g->player.player_y;
// 	// distance = sqrt(dis_x * dis_x + dis_y * dis_y);
// 	// g->rays[index].ray_angle = ray_angle;
// 	// g->rays[index].intersaction_x = hit_x;
// 	// g->rays[index].intersaction_y = hit_y;
// 	g->rays[index].distance = distance;
// 	g->rays[index].intersaction_x = hit_x;
// 	g->rays[index].intersaction_y = hit_y;
// 	// printf("intersection x = %f\n intersection y = %f\n", g->rays[index].intersaction_x, g->rays[index].intersaction_y);
// 	// g->rays[index].correct_distance = distance * cose(ray_angle - g->player.angle);
// 	//  printf("Ray[%d]: angle=%.2f°, hit=(%.2f, %.2f), dist=%.2f\n",
// 	// 		index, ray_angle * (180 / PI), hit_x, hit_y, distance);
// }

double	distanceBetweenPoints(double x1, double y1, double x2, double y2)
{
	// double dx;
	// double dy;

	// dx = x2 - x1;
	// dy = y2 - y1;

	// return (sqrt(dx * dx + dy * dy));
	return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

void	cast_rays(t_data *g, double ray_angle, int color, int index)
{
	double	horiz_distance;
	double	vert_distance;
	
	init_single_ray(g, index);
	horizental_intersection(g, ray_angle, index);
	vertical_intersection(g, ray_angle, index);
	
	if (g->rays[index].horiz_hit_found)
		horiz_distance = distanceBetweenPoints(g->player.player_x, g->player.player_y, g->rays[index].horiz_hit_x, g->rays[index].horiz_hit_y);
	else
		horiz_distance = INT_MAX;
	if (g->rays[index].vert_hit_found)
		vert_distance = distanceBetweenPoints(g->player.player_x, g->player.player_y, g->rays[index].vert_hit_x, g->rays[index].vert_hit_y);
	else
		vert_distance = INT_MAX;
	
	// printf("vertical distance = %f\n horizontal distance = %f\n", vert_distance, horiz_distance);
	if (vert_distance < horiz_distance)
	{
		g->rays[index].distance = vert_distance;
    	g->rays[index].intersaction_x = g->rays[index].vert_hit_x;
    	g->rays[index].intersaction_y = g->rays[index].vert_hit_y;
		g->rays[index].ray_angle = ray_angle;
    	g->rays[index].is_vertical = 1;
		// printf(" vert intersection x = %f\n vert intersection y = %f\n", g->rays[index].intersaction_x, g->rays[index].intersaction_y);
	} else {
    	g->rays[index].distance = horiz_distance;
    	g->rays[index].intersaction_x = g->rays[index].horiz_hit_x;
    	g->rays[index].intersaction_y = g->rays[index].horiz_hit_y;
		g->rays[index].ray_angle = ray_angle;
    	g->rays[index].is_vertical = 0;
		// printf("horiz intersection x = %f\n horiz intersection y = %f\n", g->rays[index].intersaction_x, g->rays[index].intersaction_y);
	}
	g->rays[index].distance = g->rays[index].distance * cos(ray_angle - (g->player.angle * PI / 180));


	// 	store_distance_rays(g, vert_distance, g->rays[index].vert_hit_x, g->rays[index].vert_hit_y, index);
	// else
	// 	store_distance_rays(g, horiz_distance, g->rays[index].horiz_hit_x, g->rays[index].horiz_hit_y, index);
	// g->rays[index].distance =  g->rays[index].distance * cos(ray_angle - g->player.angle); // CONVERT TO RAD
	// dda(g, g->player.player_x, g->player.player_y, g->rays[index].intersaction_x, g->rays[index].intersaction_y, 0xFF0000FF);
}


// void	cast_rays(t_data *g, double ray_angle, int color, int index)
// {
// 	double hit_x;
// 	double hit_y;
// 	double dx;
// 	double dy;
// 	int		i;


// 	hit_x = g->player.player_x;
// 	hit_y = g->player.player_y;
// 	dx = cos(ray_angle) * STEP_SIZE;
// 	dy = sin(ray_angle) * STEP_SIZE;
// 	// printf("dx = %f | dy = %f\n", dx, dy);
// 	i = 0;
// 	while (i < g->windows_width)
// 	{
// 		int map_x = (int)(hit_x / TILE);
// 		int	map_y = (int)(hit_y / TILE);

// 		// printf("map_x = %d\tmap_y = %d\n", map_x, map_y);

// 		if (map_x < 0 || map_x >= g->columns || map_y < 0 || map_y >= g->rows)
// 			break;
// 		if (g->player.map[map_y][map_x] == '1')
// 		{
// 			// double reminder_x = fmod(x, TILE);
// 			// double reminder_y = fmod(y, TILE);
// 			// printf("reminder_x = %f | reminder_y = %f\n", reminder_x, reminder_y);
// 			// x -= dx * 0.2;
// 			// y -= dy * 0.2;
// 			break;
// 		}
// 		hit_x += dx;
// 		hit_y += dy;
// 		i++;
// 	}
// 	// printf("x = %f\t y = %f\n", x, y);
// 	store_distance_rays(g, hit_x, hit_y, ray_angle, index);
// 	// int px = (int)(g->player.player_x * g->player.scale);
// 	// int py = (int)(g->player.player_y * g->player.scale);
	
// 	// int hx = (int)(x * g->player.scale);
// 	// int hy = (int)(y * g->player.scale);
// 	// dda(g, px, py, hx, hy, color);
// 	dda(g, g->player.player_x, g->player.player_y, hit_x, hit_y, color);
// 	// for (int i = 0; i < NUM_OF_RAYS; i++)
// 	// printf("Ray[%d]: angle=%f | distance=%f\n",
// 	// 		i, g->rays[i].ray_angle, g->rays[i].distance);
// }

void	draw_rays(t_data *g, int num_rays, double fov)
{
	double	start_angle;
	double	step_angle;
	double	ray_angle;
	int		i;

	i = 0;
	// num_rays = g->windows_width;
	// start_angle = g->player.angle * (PI / 180);
	start_angle = ((g->player.angle - (FOV / 2)) * (PI / 180));
	// ((g->player.angle - (FOV / 2)) * (PI / 180));
	// step_angle = fov / (num_rays - 1);
	step_angle = (FOV * (PI / 180)) / num_rays;
	// step_angle = (FOV * (PI / 180)) / (num_rays - 1);
	// printf("start angel = %f | step_angle = %f\n", start_angle, step_angle);
	while (i < num_rays)
	{
		// ray_angle = start_angle + i * step_angle;
		// printf("=====Ray_angle====== = %f\n", ray_angle);
		// if (ray_angle < 0)
        //     ray_angle += 2 * PI;
        // else if (ray_angle >= 2 * PI)
        //     ray_angle -= 2 * PI;
	// 	printf("Ray[0] = %.2f° | Ray[last] = %.2f°\n",
    //    start_angle * (180/PI),
    //    (start_angle + (num_rays - 1)*step_angle) * (180/PI));

		// cast_rays(g, ray_angle, 0xFF0000FF, i); // 0xFF0000FF 0x00FF00FF
		cast_rays(g, start_angle, 0xFF0000FF, i); // 0xFF0000FF 0x00FF00FF
		start_angle += step_angle;
		// printf("=====Ray_angle====== = %f\n", ray_angle * (180 / PI));
		// printf("isFacingDown = %d | isFacingUp = %d\n", g->rays[i].facing_down, g->rays[i].facing_up);
		// printf("isFacingRight = %d | isFacingLeft = %d\n", g->rays[i].facing_right, g->rays[i].facing_left);
		i++;
	}
	// g->rays->distance *= g->rays->distance * cos(ray_angle - (g->player.angle * (PI / 180)));
	draw_walls(g);
}

uint32_t rgb_to_hex_int(uint8_t r, uint8_t g, uint8_t b)
{
    return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}

void	draw_walls(t_data *g)
{
	double	distanceprojplan;
	double	projectedwallhight;
	int		wallstriphight;
	int		walltopPixel;
	int		wallbottompixel;
	int		i;
	int		y;

	i = 0;
	distanceprojplan = (g->windows_width / 2) / tan((FOV * (PI / 180)) / 2);
	// printf("distance projectedplan = %f\n", distanceprojplan);
	double player_angle = g->player.angle * (PI / 180);
	// printf("- - - -- - -- d : %f\n", distanceprojplan);
	while (i < NUM_OF_RAYS)
	{
		// double correct_distance = g->rays[i].distance; //* cos(g->rays[i].ray_angle - player_angle); //* cos(g->rays[i].ray_angle - (g->player.angle * (PI / 180)));
		projectedwallhight = (TILE / g->rays[i].distance) * distanceprojplan;
		// if (correct_distance < 0.0001)
        //     correct_distance = 0.0001;
		// projectedwallhight = (TILE / distanceprojplan) * correct_distance;
		// printf("- - - -- - -- w : %f\n", projectedwallhight);
		wallstriphight = (int)projectedwallhight;
		walltopPixel = (WIN_H / 2) - (wallstriphight / 2);
		if (walltopPixel < 0)
			walltopPixel = 0;
		
		wallbottompixel = (WIN_H / 2) + (wallstriphight / 2);
		if (wallbottompixel > WIN_H)
			wallbottompixel = WIN_H;
		
		y = 0;
		while (y < walltopPixel)
			put_pixel(g, &g->img, i, y++, (int)rgb_to_hex_int(g->cub->textures.f[0],g->cub->textures.f[1],g->cub->textures.f[2]));  // Sky blue

		// Draw textured wall
		draw_textured_wall(g, i, walltopPixel, wallbottompixel, wallstriphight);

		// Draw floor
		y = wallbottompixel;
		while (y < WIN_H)
			put_pixel(g, &g->img, i, y++, (int)rgb_to_hex_int(g->cub->textures.c[0],g->cub->textures.c[1],g->cub->textures.c[2])); // Green floor

		i++;
	}
}
