#include "cub3d.h"
#include <math.h>


// | Condition                    | Wall Type  | Direction | Texture returned |
// | ---------------------------- | ---------- | --------- | ---------------- |
// | is_vertical && facing_right  | vertical   | right     | east             |
// | is_vertical && !facing_right | vertical   | left      | west             |
// | !is_vertical && facing_down  | horizontal | down      | south            |
// | !is_vertical && !facing_down | horizontal | up        | north            |


void	load_textures(t_data *g) //katsobha f memory f format li MLX42 tfhm (RGBA)
{
	// MLX42 katssteml stb_image (lib C) bach tdecode had format PNG
	// kol pixel fih 4 bytes: R, G, B, A
	mlx_texture_t	*s;
	g->cub->textures.north = mlx_load_png(g->cub->textures.path_north);
	g->cub->textures.south = mlx_load_png(g->cub->textures.path_south);
	g->cub->textures.east = mlx_load_png(g->cub->textures.path_east);
	g->cub->textures.west = mlx_load_png(g->cub->textures.path_west);
	
	// Check if all textures loaded successfully
	if (!g->cub->textures.north || !g->cub->textures.south || 
		!g->cub->textures.east || !g->cub->textures.west)
	{
		printf("Error: Failed to load textures\n");
		if (g->cub->textures.north)
			mlx_delete_texture(g->cub->textures.north);
		if (g->cub->textures.south)
			mlx_delete_texture(g->cub->textures.south);
		if (g->cub->textures.east)
			mlx_delete_texture(g->cub->textures.east);
		if (g->cub->textures.west)
			mlx_delete_texture(g->cub->textures.west);
			
			exit(1); // ft_free(); //add
	}
	
	// Textures loaded successfully
}

mlx_texture_t	*get_wall_texture(t_data *g, int ray_index) // ****************************
{
	// North (fouq)

	// South (lta7t)

	// East (limin)

	// West (lisr)
	// Determine which texture to use based on wall direction
	if (g->rays[ray_index].is_vertical)
	{
		// Vertical wall hit - check if facing east or west
		if (g->rays[ray_index].facing_right)
			return (g->cub->textures.east);
		else
			return (g->cub->textures.west);
	}
	else
	{
		// Horizontal wall hit - check if facing north or south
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
	
	// Normalize wall_x to 0-1 range within the tile
	wall_x = fmod(wall_x, TILE) / TILE;
	
	// Convert to texture coordinate
	texture_x = (int)(wall_x * texture->width);
	
	// Ensure texture_x is within bounds
	if (texture_x < 0)
		texture_x = 0;
	if (texture_x >= texture->width)
		texture_x = texture->width - 1;
	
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
	
	// Ensure texture_y is within bounds
	if (texture_y < 0)
		texture_y = 0;
	if (texture_y >= texture->height)
		texture_y = texture->height - 1;
	
	return (texture_y);
}

void	draw_textured_wall(t_data *g, int ray_index, int wall_top, int wall_bottom, int wall_height)
{
	mlx_texture_t	*texture;
	int				texture_x;
	int				texture_y;
	int				y;
	uint32_t		color;
	uint8_t			*pixel;
	
	texture = get_wall_texture(g, ray_index);
	texture_x = get_texture_x(texture, g, ray_index);
	
	y = wall_top;
	while (y < wall_bottom)
	{
		texture_y = get_texture_y(texture, y, wall_height);
		
		// Get pixel data from texture using bytes_per_pixel
		pixel = &texture->pixels[(texture_y * texture->width + texture_x) * texture->bytes_per_pixel];
		
		// Convert pixel data to 32-bit color based on bytes_per_pixel
		if (texture->bytes_per_pixel == 4)
		{
			// RGBA format - MLX42 uses RGBA order (like 0x87CEEBFF)
			color = (pixel[0] << 24) | (pixel[1] << 16) | (pixel[2] << 8) | pixel[3];
		}
		else if (texture->bytes_per_pixel == 3)
		{
			// RGB format
			color = (0xFF << 24) | (pixel[0] << 16) | (pixel[1] << 8) | pixel[2];
		}
		// else
		// {
		// 	// Fallback to white
		// 	color = 0xFFFFFFFF;
		// }
		
		// Draw the pixel
		put_pixel(g, &g->img, ray_index, y, color);
		y++;
	}
}

void	cleanup_textures(t_data *g)
{
	if (g->cub->textures.north)
		mlx_delete_texture(g->cub->textures.north);
	if (g->cub->textures.south)
		mlx_delete_texture(g->cub->textures.south);
	if (g->cub->textures.east)
		mlx_delete_texture(g->cub->textures.east);
	if (g->cub->textures.west)
		mlx_delete_texture(g->cub->textures.west);
}
