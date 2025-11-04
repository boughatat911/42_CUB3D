#include "cub3d.h"

void find_player(t_data *g)
{
    int	x;
	int	y;

	y = 0;	
	while (g->player.map[y])
    {
		x = 0;
        while (g->player.map[y][x])
        {
            if (g->player.map[y][x] == 'P')
            {
                g->player.player_x = x * TILE + TILE / 2;
                g->player.player_y = y * TILE + TILE / 2;
				// printf("player x = %d\tplayer y = %d\n", g->player.player_x, g->player.player_y);
                return;
            }
			x++;
        }
		y++;
    }
}

void put_pixel(t_data *g, t_img *img, int x, int y, int color)
{
    if (x < 0 || y < 0 || x >= g->windows_width || y >= g->windows_hight)
        return;
    mlx_put_pixel(img->img, x, y, color);
}

void draw_rect(t_data *g ,t_img *img, int x, int y, int w, int h, int color)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
            put_pixel(g, img, x + i, y + j, color);
}

void draw_circle(t_data *g, t_img *img, int cx, int cy, int r, int color)
{
    for (int y = -r; y <= r; y++)
        for (int x = -r; x <= r; x++)
            if (x*x + y*y <= r*r)
                put_pixel(g, img, cx + x, cy + y, color);
}

void	map_width_hight(t_data *g)
{
	int	y;
	int	len;
	
	y = 0;
	g->columns = 0;
	g->rows = 0;
    while(g->player.map[y])
    {
        len = ft_strlen(g->player.map[y]);
        if (len > g->columns)
            g->columns = len;
		g->rows++;
		y++;
    }
}

void render(t_data *g)
{
	int	y;
	int	x;

	y = 0;
	// map_width_hight(g);
	// printf("width = %d | hight = %d\n", g->columns, g->rows);
	// g->player.scale_x = (double)WIN_W / (g->columns * TILE);
	// g->player.scale_y = (double)WIN_H / (g->rows * TILE);
    // if(g->player.scale_x < g->player.scale_y)
	// 	g->player.scale = g->player.scale_x;
	// else
	//  	g->player.scale = g->player.scale_y;
	// printf("scale_x = %f | scale_y = %f | [scale] = %f\n", g->player.scale_x, g->player.scale_y, g->player.scale);
	// int map_pixel_width  = (int)(g->columns * TILE * g->player.scale);
	// int map_pixel_height = (int)(g->rows * TILE * g->player.scale);
	// printf("map_pixel width = %d | map_pixel_hight = %d\n", map_pixel_width, map_pixel_height);
	// g->player.offset_x = (WIN_W - map_pixel_width) / 2;
	// g->player.offset_y = (WIN_H - map_pixel_height) / 2;
	// g->player.offset_x = 0;
	// g->player.offset_y = 0;

	// clear screen (draw black background)
	// while(y <= g->windows_hight)
	// {
	// 	x = 0;
    //     while(x <= g->windows_width)
	// 	{
    //         put_pixel(g, &g->img, x, y, 0x000000FF); // black (RGBA)
	// 		x++;
	// 	}
	// 	y++;
	// }

	// // draw walls
	// y = 0;
	// while(g->player.map[y])
    // {
	// 	x = 0;
    //     while(g->player.map[y][x])
    //     {
	// 		// ==== after
	// 		int sx = (int)(x * TILE);
	// 		int sy = (int)(y * TILE );
    //         if (g->player.map[y][x] == '1') // wall
    //         {
	// 			// ===== before
	// 			// int sx = (int)(x * TILE); //* g->player.scale) ;//+ g->player.offset_x;
	// 			// int sy = (int)(y * TILE );//* g->player.scale) ;//+ g->player.offset_y;
	// 			// int size  = (int)(TILE * g->player.scale);
	// 			draw_rect(g, &g->img, sx, sy , TILE - 1, TILE - 1, 0x000000FF); // grey RGBA 0xAAAAAAFF
    //         }
	// 		else if (g->player.map[y][x] == '0')
	// 			draw_rect(g, &g->img, sx, sy , TILE - 1, TILE - 1, 0xFFFFFFFF);
	// 		x++;
    //     }
	// 	y++;
    // }

	// draw player
	// int px = (int)(g->player.player_x * g->player.scale) ;//+ g->player.offset_x;
	// int py = (int)(g->player.player_y * g->player.scale) ;//+ g->player.offset_y;
	// printf("new player_x %d | new player_y = %d\n", g->player.new_player_x, g->player.new_player_y);
	int px = (int)(g->player.player_x );//* g->player.scale);
	int py = (int)(g->player.player_y );//* g->player.scale);

	int npx = (int)(g->player.new_player_x );//* g->player.scale);
	int npy = (int)(g->player.new_player_y );//* g->player.scale);

	int lx = px + cos((g->player.angle) * (PI / 180)) * 100;
	int ly = py + sin((g->player.angle) * (PI / 180)) * 100;

	// draw_circle(g, &g->img, lx, ly, 10, 0x000000FF); // third circle black // 0x8B0000FF
	
	draw_rays(g, NUM_OF_RAYS, FOV);
	// int len_line = 10;
	// int lx = px + cos(g->player.angle) * len_line;
	// int	ly = py + sin(g->player.angle) * len_line;
	// printf("px = %d | py = %d\n", px, py);
	// printf("npx = %d | npy = %d\n", npx, npy);
	// printf("player angle = %f | lx = %d | ly = %d\n", g->player.angle, lx, ly);
	// dda(g, px, py, lx, ly, 0x00FF00FF); // draw red line
	// int pr = (int)(PLAYER_RADIUS * g->player.scale);
	// if (pr < 2) pr = 2;
	// draw_circle(g, &g->img, npx, npy, 10, 0x0000FFFF); // second circle the next move // red cercle 0xFF0000FF
	// draw_circle(g, &g->img, px, py, 10, 0x0000FFFF); // the player circle blue RGBA
}

void handle_key(mlx_key_data_t keydata, void *param)
{
    t_data *g = (t_data*)param;

	double delta_x = cos(g->player.angle * (PI / 180)) * PLAYER_SPEED;
	double delta_y = sin(g->player.angle * (PI / 180)) * PLAYER_SPEED;
	int map_x;
	int	map_y;
	// int px = (int)(g->player.player_x * g->player.scale);
	// int py = (int)(g->player.player_y * g->player.scale);
	// double new_x = px + delta_x;
	// double new_y = py + delta_y;

	g->player.new_player_x = g->player.player_x + delta_x;
	g->player.new_player_y = g->player.player_y + delta_y;

	// printf("\n----------------------------------------------------------------------\n");
	// // printf("player_x = %d | player_y = %d\n", px, py);
	// printf("delta_x = %f | delta_y = %f\n", delta_x, delta_y);
	// printf("new_x = %f | new_y = %f\n", new_x, new_y);

    if (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT)
    {
        if (keydata.key == MLX_KEY_ESCAPE)
            exit(0);
        if (keydata.key == MLX_KEY_S) {
			g->player.new_player_x = g->player.player_x - delta_x;
			g->player.new_player_y = g->player.player_y - delta_y;
			
			map_x = (int)(g->player.new_player_x / TILE);
			map_y = (int)(g->player.new_player_y / TILE);
			
			if (g->player.map[map_y][map_x] != '1'){
				g->player.player_x = g->player.new_player_x;
				g->player.player_y = g->player.new_player_y;
			}
			// g->player.player_x += g->player.new_player_x;
			// g->player.player_y += g->player.new_player_y;
		}
        if (keydata.key == MLX_KEY_W) {
			g->player.new_player_x = g->player.player_x + delta_x;
			g->player.new_player_y = g->player.player_y + delta_y;

			map_x = (int)(g->player.new_player_x / TILE);
			map_y = (int)(g->player.new_player_y / TILE);
			if (g->player.map[map_y][map_x] != '1'){
				g->player.player_x = g->player.new_player_x;
				g->player.player_y = g->player.new_player_y;
			}
			// g->player.player_x += sin(g->player.angle) * PLAYER_SPEED / 2;
			// g->player.player_y += cos(g->player.angle) * PLAYER_SPEED / 2;
		}
        if (keydata.key == MLX_KEY_D)
		{
			double	right_delta_x = cos((g->player.angle + 90) * (PI / 180)) * PLAYER_SPEED;
			double	right_delta_y = sin((g->player.angle + 90) * (PI / 180)) * PLAYER_SPEED;
			
			g->player.new_player_x = g->player.player_x + right_delta_x;
    		g->player.new_player_y = g->player.player_y + right_delta_y;

    		// Then check collision
    		map_x = (int)(g->player.new_player_x / TILE);
    		map_y = (int)(g->player.new_player_y / TILE);
    
    		if (g->player.map[map_y][map_x] != '1')
    		{
    		    g->player.player_x = g->player.new_player_x;
    		    g->player.player_y = g->player.new_player_y;
    		}
			// g->player.player_x += PLAYER_SPEED;
			// g->player.player_y += PLAYER_SPEED;
		}
        if (keydata.key == MLX_KEY_A) 
		{
			double	left_delta_x = cos((g->player.angle - 90) * (PI / 180)) * PLAYER_SPEED;
			double	left_delta_y = sin((g->player.angle - 90) * (PI / 180)) * PLAYER_SPEED;
			
			g->player.new_player_x = g->player.player_x + left_delta_x;
    		g->player.new_player_y = g->player.player_y + left_delta_y;
				
    		// Then check collision
    		map_x = (int)(g->player.new_player_x / TILE);
    		map_y = (int)(g->player.new_player_y / TILE);
				
    		if (g->player.map[map_y][map_x] != '1')
    		{
    		    g->player.player_x = g->player.new_player_x;
    		    g->player.player_y = g->player.new_player_y;
    		}
			// g->player.player_x -= PLAYER_SPEED;
			// g->player.player_y -= PLAYER_SPEED;

		}
		if (keydata.key == MLX_KEY_LEFT) 
		{
			g->player.angle -= ROTATIONSPEED;
			if (g->player.angle < 0)
				g->player.angle += 360;
		}
		if (keydata.key == MLX_KEY_RIGHT) 
		{
			g->player.angle += ROTATIONSPEED;
			if (g->player.angle > 360)
				g->player.angle -= 360;
		}
    }
    render(g);
}

void	init_data(t_data *g)
{
	int i;

	i = 0;
	while (i < NUM_OF_RAYS)
	{
		g->rays[i].facing_down = 0;
		g->rays[i].facing_up = 0;
		g->rays[i].facing_right = 0;
		g->rays[i].facing_left = 0;
		g->rays[i].ray_angle = 0;
		g->rays[i].horiz_hit_x = 0;
		g->rays[i].horiz_hit_y = 0;
		g->rays[i].vert_hit_x = 0;
		g->rays[i].vert_hit_y = 0;
		g->rays[i].vert_hit_found = 0;
		g->rays[i].horiz_hit_found = 0;
		i++;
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

int main(int ac, char **av)
{
    // t_data g;

   	// char *map[] = {"11111111111111111111111111111111111",
	// 			   "10000010000000000000000000100000001",
    // 			   "10000010000000111000000000100000001",
    // 			   "10000000000000000000000000000000001",
    // 			   "10000000000100000000000000001000001",
    // 			   "10000000000010000000000000000000001",
    // 			   "10000000000000000000000000000000001",
	// 			   "10000000000000000000000000000000001",
	// 			   "10000000000000000000000000000000001",
	// 			   "10000000000000000000000000000000001",
	// 			   "10000000001000000000000000000000001",
	// 			   "10000000010000000000000000000000001",
	// 			   "10000000000000000111000000000000001",
	// 			   "10000000000000000001000000000000001",
	// 			   "11110000000000000P01000000000000001",
	// 			   "10000000000000100001000000000000001",
	// 			   "10000000000000111111000000000000001",
	// 			   "10000000000000000000000000000000111",
	// 			   "10000000000000000000000000000000001",
	// 			   "10000000000000000000000000000000001",
	// 			   "10000000000000000000000000000000001",
    // 			   "10000000000000000000000000000000001",
    // 			   "10000000000000000000000000000000001",
    // 			   "10000000100000000001000000000100001",
    // 			   "10000000000000000001000000000000001",
    // 			   "10000000000000000001000000000000001",
    // 			   "11111111111111111111111111111111111",
	// 			   NULL,
	// };

    // char *map[] = {
	// 	"11111111111111111111111111111111111",
	// 	"11100000011000000000110000000000001",
	// 	"11100010110000011100000000000000011",
	// 	"11100011001000000000000000000000111",
	// 	"111111111011000P1110000000000001111",
	// 	"10000000001100000111011111111111111",
	// 	"11110111111111011100000010001111111",
	// 	"11110111111111011101010010001111111",
	// 	"11000000110101011100000010001111111",
	// 	"10000000000000001100000010001111111",
	// 	"10000000000000001101010010001111111",
	// 	"11000001110101011111011110011111111",
	// 	"11110111011101011101011110100011111",
	// 	"11111111111111111111111111111111111",
	// 	NULL,
	// };
	// t_cub3D *cub;
	// g = malloc(sizeof(t_data));
    t_data g;
	int i;

	g.cub = malloc(sizeof(t_cub3D));

	memset(g.cub, 0, sizeof(t_cub3D));

	i = 0;
	if (ac != 2)
		return (write(2,"Error\n", 6));
	while (av[1][i])
		i++;
	i -=4;
	// if (strncmp(&av[1][i], ".cub", 5))
	// 	ft_clean();
	if (parsing(g.cub, av[1]))
		return (printf("Error parsing\n"), 2);
	// printf("good\n");
	g.cub->map[g.cub->p_y][g.cub->p_x] = 'P';
	i = 0;
    while (g.cub->map[i])
	{
		i++;
	}
	// printf("%d\n", i);
	g.cub->new_map = malloc(sizeof(char *) * (i + 1));
	i = 0;
	while (g.cub->map[i])
    {
        int j = 0;
        // printf("[%d]\n", g.cub->width);
		g.cub->new_map[i] = malloc((g.cub->width + 1) * sizeof(char));
        // printf("$$$$$$$$$$> %d\n", g.cub->width);
        // memset(g.cub->new_map[i], '1', sizeof(g.cub->width +1));
        
        while (g.cub->map[i][j])
        {
            if (g.cub->map[i][j] == ' ' || g.cub->map[i][j] == '\n')
                g.cub->new_map[i][j] = '1';
            else
                g.cub->new_map[i][j] = g.cub->map[i][j];       
            j++;
        }
        while(j < g.cub->width)
        {
            // printf("++++++++++++++++++++++++++\n");
            g.cub->new_map[i][j] = '1';
            j++;
        }
            g.cub->new_map[i][j] = '\0';
        i++;
    }
    g.cub->new_map[i]= NULL;

    // i = 0;
    // while (g.cub->new_map[i])
    // {
    //     int j = 0;
    //     while (g.cub->new_map[i][j])
    //     {
    //         printf("%c", cub->new_map[i][j]);
    //         /* code */
    //         j++;
    //     }
    //     printf("\n");
        
    //     /* code */
    //     i++;
    // }
	print_map(g.cub->new_map);
	
	// exit(0);
	g.player.angle = 90;
    g.player.map = g.cub->map;
	// init_data(&g);
    find_player(&g);
	map_width_hight(&g);
	g.windows_width = WIN_W;//g.columns * TILE;
	g.windows_hight = WIN_H; //g.rows * TILE;
    g.mlx_init = mlx_init(g.windows_width, g.windows_hight, "cub3d", false);
    g.img.img = mlx_new_image(g.mlx_init, g.windows_width, g.windows_hight);

    mlx_image_to_window(g.mlx_init, g.img.img, 0, 0);
	
	// Load textures
	load_textures(&g);

    render(&g);
	// draw_rays(&g, NUM_OF_RAYS, FOV);
    mlx_key_hook(g.mlx_init, handle_key, &g);
    mlx_loop(g.mlx_init);
    
    // Cleanup
    cleanup_textures(&g);
    mlx_terminate(g.mlx_init);
}
