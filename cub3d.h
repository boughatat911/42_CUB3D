/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 21:36:46 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/12 12:28:46 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# include <stdio.h>
# include <unistd.h>
# include "MLX42/include/MLX42/MLX42.h"
# include <stdlib.h>
# include <fcntl.h>
# include <math.h>
# include <limits.h>

# define MALLOC 1
# define FREE 0
# define PLAYER_RADIUS 10
# define PLAYER_SPEED 10
# define WIN_W 1920
# define WIN_H 1080 
# define TILE 32
# define PI 3.14159265358979323846264338327950288
# define FOV 60
# define STEP_SIZE 1.0
# define NUM_OF_RAYS  WIN_W
# define ROTATIONSPEED 5

typedef struct s_list
{
	void			*ptr;
	struct s_list	*next;
}	t_malloc;

typedef struct s_rays{
	double	intersaction_x;
	double	intersaction_y;
	double	distance;
	double	ray_angle;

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
	int		is_vertical;
	double	depart;
}	t_rays;

typedef struct s_player{
	double		player_x;
	double		player_y;
	double		new_player_x;
	double		new_player_y;
	double		rotation_angle;
	char		**map;
	double		scale;
	int			offset_x;
	int			offset_y;
	double		angle;

}	t_player;

typedef struct s_textures
{
	mlx_texture_t	*north;
	mlx_texture_t	*south;
	mlx_texture_t	*east;
	mlx_texture_t	*west;
	char			*path_north;
	char			*path_south;
	char			*path_west;
	char			*path_east;
	int				f[3];
	int				c[3];
	int				count_n;
	int				count_s;
	int				count_w;
	int				count_e;
	int				count_f;
	int				count_c;
	int				fd;
	int				count;

}	t_textures;

typedef struct s_cub3D
{
	t_textures	textures;
	int			fd;
	int			texture_x;
	int			texture_y;
	char		**map;
	char		**t_map;
	char		**new_map;
	int			width;
	int			flag;
	int			p_flag;
	int			p_x;
	int			p_y;
	int			p_char;
	int			t_flag;

}	t_cub3D;

typedef struct s_data {
	void			*mlx_init;
	void			*mlx_window;
	void			*img;
	int				columns;
	int				rows;
	int				windows_width;
	int				windows_hight;
	t_player		player;
	t_rays			rays[NUM_OF_RAYS];
	t_textures		textures;
	t_cub3D			*cub;
	int				ray_index;
}	t_data;

// tools

void			*ft_malloc(size_t size, int call);
void			ft_bzero(void *s, size_t n);
char			**ft_split(char const *s, char c);
int				ft_atoi_rgb(char *str);
char			*get_next_line(int fd);
char			*ft_strchr(char *s, int c);
char			*ft_strjoin(char *s1, char *s2);
char			*ft_strdup(char *s1);
char			*ft_substr(char *s, unsigned int start, size_t len);
size_t			ft_strlen(char *s);
char			**ft_strjoin2d(char **s1, char *s2);
int				ft_strcmp(char *s1, char *s2);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
void			ft_clean(t_data *g);

//parsing 

int				ft_we(t_cub3D *cub, char	*str, int count);
int				ft_so(t_cub3D *cub, char	*str, int count);
int				ft_ea(t_cub3D *cub, char	*str, int count);
int				ft_no(t_cub3D *cub, char	*str, int count);
int				ft_f(t_cub3D *cub, char	*str, int count);
int				ft_c(t_cub3D *cub, char	*str, int count);

void			check_png_path(t_data *g);
void			path_upadte(t_cub3D *cub);
void			ft_parsing(t_data *g, char *av);
void			resize_map(t_data *g);
char			*rm(char *str);
int				join_map(t_cub3D *cub, int fd, char *new);
void			player_position(t_cub3D *cub, char c, int x, int y);
int				check_color(t_cub3D *cub, char **spl, char c);
int				map_chek_2(char **map, int j, int width, int height);
int				map_parsing(t_cub3D *cub, char *str);
int				map_check(char **map);
int				get_max_width(char **lines);
int				pl_pos(t_cub3D *cub, int y, int x);
size_t			ft_count_2d(char **arr);
int				count_2d(char **str);
int				fille_map(t_cub3D *cub, int line);
void			init_single_ray(t_data *g, int index);
void			handle_key(mlx_key_data_t key, void *param);

// raycastng 

void			draw_rays(t_data *g, int num_rays);
void			draw_walls(t_data *g);
void			vertical_intersection(t_data *g, double ray_angle, \
int rayIndex);
void			horizontal_intersection(t_data *g, double ray_angle, \
int rayIndex);
double			distance_between_points(double x1, double y1, double x2, \
double y2);
double			normalize_angle(double angle);
void			put_pixel(t_data *g, int x, int y, int color);
void			load_textures(t_data *g);
t_data			*ft_data(t_data *g, int flag);
mlx_texture_t	*get_wall_texture(t_data *g, int ray_index);
int				get_texture_x(mlx_texture_t *texture, t_data *g, int ray_index);
int				get_texture_y(mlx_texture_t *texture, int y, int wall_height);
void			draw_textured_wall(t_data *g, int wall_top, int wall_bottom, \
int wall_h);
int				player_angle(char c);

#endif