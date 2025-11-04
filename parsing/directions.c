#include "../cub3d.h"

int	ft_no(t_cub3D *cub, char	*str, int count)
{
	int fd;

	// fd = open(str, O_RDONLY);
	// if (fd == -1)
	// 	return (1);
	// printf(">>>>>>>>>>>>[%s]\n", str);
	// close(fd);
	if (count != 2)
		return (1);
	cub->textures.path_north = str;
	cub->textures.count++;
	return (0);
}

int	ft_so(t_cub3D *cub, char	*str, int count)
{
	int fd;

	// fd = open(str, O_RDONLY);
	// if (fd == -1)
	// 	return (1);
	// close(fd);
	if (count != 2)
		return (1);
	cub->textures.path_south = str;
	cub->textures.count++;
	return (0);
}

int	ft_we(t_cub3D *cub, char	*str, int count)
{
	int fd;

	// fd = open(str, O_RDONLY);
	// if (fd == -1)
	// 	return (1);
	// close(fd);
	if (count != 2)
		return (1);
	cub->textures.path_west = str;
	cub->textures.count++;
	return (0);
}

int	ft_ea(t_cub3D *cub, char	*str, int count)
{
	int fd;

	// fd = open(str, O_RDONLY);
	// if (fd == -1)
	// 	return (1);
	// close(fd);

	if (count != 2)
		return (1);
	cub->textures.path_east = str;
	cub->textures.count++;
	return (0);
}

int	ft_f(t_cub3D *cub, char	*str, int count)
{
	int		i;
	int		p;
	char	**spl;

	i = 0;
	p = 0;
	if (count != 2)
		return (1);
	if (str)
	cub->textures.count++;
	while (str[i])
	{
		if (str[i] == ',')
			p++;
		i++;
	}
	if (p != 2)
		return (printf("f\n"), 1);
	spl = ft_split(str, ',');
	cub->textures.f[1] = ft_atoi_pro(spl[0]);
	cub->textures.f[2] = ft_atoi_pro(spl[1]);
	cub->textures.f[3] = ft_atoi_pro(spl[2]);
	if (cub->textures.f[3] == -1 || cub->textures.f[2] == -1 || cub->textures.f[1] == -1)
		return (1);
	return (0);
}

int	ft_c(t_cub3D *cub, char	*str, int count)
{
	int		i;
	int		p;
	char	**spl;

	i = 0;
	p = 0;
	if (count != 2|| !str)
		return (1);
	cub->textures.count++;
	while (str[i])
	{
		if (str[i] == ',')
			p++;
		i++;
	}
	if (p != 2)
		return (printf("c\n"), 1);
	spl = ft_split(str, ',');
	if (count_2d(spl) != 3)
		return (1);
	cub->textures.c[1] = ft_atoi_pro(spl[0]);
	cub->textures.c[2] = ft_atoi_pro(spl[1]);
	cub->textures.c[3] = ft_atoi_pro(spl[2]);
	if (cub->textures.c[1] == -1 || cub->textures.c[2] == -1 || cub->textures.c[3] == -1)
		return (printf("c2\n"), 1);
	return (0);
}
