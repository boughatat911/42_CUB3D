#ifndef CUB3D_H
#define CUB3D_H
#ifndef BUFFER_SIZE
#define BUFFER_SIZE 1024
#endif

// # ifndef BUFFER_SIZE
// #  define BUFFER_SIZE 1337
// # endif
#include <stdio.h>
#include <unistd.h>
// #include <mlx.h>
//#include "/mnt/homes/ayameur/Desktop/MLX42/include/MLX42/MLX42.h"
#include "MLX42/include/MLX42/MLX42.h"
#include <stdlib.h>
#include <fcntl.h>
#include <math.h>
#include <limits.h>
#include <string.h>



#define	GRID_SIZE 50
#define	PLAYER_RADIUS 10
#define PLAYER_SPEED 10
#define WIN_W 1200
#define	WIN_H 900
#define TILE 32
#define PI 3.1415926535
#define FOV 60 //(PI / 3) // or FOV 60 * (PI / 180) // PI == 180 degree so 180/3 == 60 degree 
#define	STEP_SIZE 1.0
#define	NUM_OF_RAYS  WIN_W
#define ROTATIONSPEED 5
// #define	MAX_RAYS 500

typedef struct s_rays{

	double	intersaction_x;
	double	intersaction_y;
	double	distance;
	double	ray_angle;
	// double	correct_distance;
	int		facing_up;
	int		facing_down;
	int		facing_right;
	int		facing_left;
	int		horiz_hit_found;
	int		vert_hit_found;
	double	horiz_hit_x;
	double	horiz_hit_y;
	double	vert_hit_x;
	double	vert_hit_y; 
	// double 	wallHit_X;
	// double	Wallhit_Y;





	int		is_vertical;
	double	depart;
}	t_rays;

typedef struct s_img
{
    void    *img;
    char    *addr;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
}   t_img;

typedef	struct s_fov_player{

	float	cordinat_x;
	float	cordinat_y;
	int		ray;
	float	intersaction_Px;
	float	intersaction_Py;
	int		wall_dis;
	int		angle;

}	t_fov_player;

typedef struct s_player{
	
	int		player_x;
	int		player_y;
	int		new_player_x;
	int		new_player_y;
	double	rotation_angle;
	char	**map;
	double	scale;
	int		offset_x;
	int		offset_y;
	float	angle;
	// t_data	*data;
}	t_player;


typedef struct s_textures
{
	mlx_texture_t	*north;
	mlx_texture_t	*south;
	mlx_texture_t	*east;
	mlx_texture_t	*west;
	char	*path_north;
	char	*path_south;
	char	*path_west;
	char	*path_east;
	int		f[4];
	int		c[4];
	// int		n;
	// int		s;
	// int		w;
	// int		e;
	int fd;
	int count;
}	t_textures;

typedef struct s_cub3D
{
	
	t_textures	textures;
	char **map;
	char **t_map;
	char **new_map;
	int width;
	int flag;
	int p_flag;
	int p_x; // p = player
	int p_y;
	int p_char;

}	t_cub3D;
typedef struct s_data{

	void			*mlx_init;
	void			*mlx_window;
	// void			*img;
	int				columns;
	int				rows;
	int				windows_width;
	int				windows_hight;
	t_player		player;
	t_fov_player	fov;
	t_rays			rays[NUM_OF_RAYS];
	t_img			img;
	// t_textures		textures;
	t_cub3D			*cub;

}	t_data;
// ---------------------------------------------------------------------
// ---------------------------------------------------------------------

int parsing(t_cub3D *cub, char *str);
int map_check(char **map);
// int fill_map(t_cub3D *cub, int line, char *str);
int get_max_width(char **lines);
int trim_line_length(char *line);
int pl_pos(t_cub3D *cub, int y, int x);
char	**ft_strjoin2d(char **s1, char *s2);
size_t	ft_count_2d(char **arr);
int count_2d(char **str);
int	ft_strcmp(char *s1, char *s2);
int 	fille_map(t_cub3D *cub, int line, char *str);
char	**ft_split(char const *s, char c);
int		ft_atoi_pro(char *str);
char	*get_next_line(int fd);
char	*ft_strchr(char *s, int c);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_strdup(char *s1);
char	*ft_substr(char *s, unsigned int start, size_t len);
size_t	ft_strlen(char *s);
int		ft_atoi_pro(char *str);
int	ft_we(t_cub3D *cub, char	*str, int count);
int	ft_so(t_cub3D *cub, char	*str, int count);
int	ft_ea(t_cub3D *cub, char	*str, int count);
int	ft_f(t_cub3D *cub, char	*str, int count);
int	ft_c(t_cub3D *cub, char	*str, int count);
int	ft_no(t_cub3D *cub, char	*str, int count);

int		ft_strncmp(const char *s1, const char *s2, size_t n);

void print_map(char **map);

// ---------------------------------------------------------------------

// char	*get_next_line(int fd);
void	reading_map(t_data *game, char *av);

void	init_data(t_data *g);
void	init_single_ray(t_data *g, int index);
void	put_texture(t_data *game, char **map);
int		get_map_width(char **map);
int		get_map_hight(char **map);
void	player_pos(t_player *player);

// void	move_player(t_data *game, int x, int y);

void	draw_grid(t_data *data, int cam_x, int cam_y);
void	dda(t_data *game, int x0, int x1, int y0, int y1, int color);

void	handle_key(mlx_key_data_t key, void *param);
void	render(t_data *g);

void	draw_rays(t_data *g, int num_rays, double fov);
void	draw_walls(t_data *g);
void	vertical_intersection(t_data *g, double ray_angle, int rayIndex);
void	horizental_intersection(t_data *g, double ray_angle, int rayIndex);
double	distanceBetweenPoints(double x1, double y1, double x2, double y2);
double normalizeAngle(double angle);

void	*make_square_img(t_data *game, int tile_size, int r, int g, int b);
// void	draw_circle(t_data *game, int width, int hight, int radius, int color);
void put_pixel(t_data *g, t_img *img, int x, int y, int color);

char	*ft_strjoin(char *s1, char *s2);
// char	*ft_substr(char	const *s, unsigned int start, size_t len);
// char	*ft_strchr(const char *s, int c);
// size_t	ft_strlen(const char *str);
char	*ft_strdup(char *s1);

// Texture functions
void	load_textures(t_data *g);
void	cleanup_textures(t_data *g);
mlx_texture_t	*get_wall_texture(t_data *g, int ray_index);
int		get_texture_x(mlx_texture_t *texture, t_data *g, int ray_index);
int		get_texture_y(mlx_texture_t *texture, int y, int wall_height);
void	draw_textured_wall(t_data *g, int ray_index, int wall_top, int wall_bottom, int wall_height);
#endif