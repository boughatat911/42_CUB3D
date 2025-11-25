/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools_5.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:35:43 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/12 12:35:41 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*rm(char *str)
{
	char	*new;
	int		i;

	if (!str || !*str)
		return (NULL);
	new = ft_malloc(ft_strlen(str) + 1, MALLOC);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		new[i] = str[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

t_data	*ft_data(t_data *g, int flag)
{
	static t_data	*tmp;

	if (flag == 1)
		tmp = g;
	return (tmp);
}

int	player_angle(char c)
{
	if (c == 'N')
		return (270);
	if (c == 'W')
		return (180);
	if (c == 'S')
		return (90);
	if (c == 'E')
		return (0);
	return (0);
}

void	path_upadte(t_cub3D *cub)
{
	cub->textures.path_north = rm(cub->textures.path_north);
	cub->textures.path_south = rm(cub->textures.path_south);
	cub->textures.path_east = rm(cub->textures.path_east);
	cub->textures.path_west = rm(cub->textures.path_west);
}

void	check_png_path(t_data *g)
{
	int	fd1;
	int	fd2;
	int	fd3;
	int	fd4;

	path_upadte(g->cub);
	fd1 = open(g->cub->textures.path_east, O_RDONLY);
	fd2 = open(g->cub->textures.path_west, O_RDONLY);
	fd3 = open(g->cub->textures.path_north, O_RDONLY);
	fd4 = open(g->cub->textures.path_south, O_RDONLY);
	if (fd1 == -1 || fd2 == -1 || fd3 == -1 || fd4 == -1)
	{
		if (fd1 != -1)
			close(fd1);
		if (fd2 != -1)
			close(fd2);
		if (fd3 != -1)
			close(fd3);
		if (fd4 != -1)
			close(fd4);
		write(2, "Error: Failed to load textures\n", 32);
		ft_malloc(0, FREE);
	}
	return (close(fd1), close(fd2), close(fd3), close(fd4), (void)fd1);
}
