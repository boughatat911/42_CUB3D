/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:36:10 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 22:00:40 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	count_2d(char **str)
{
	int	i;

	i = 0;
	if (!str || !*str)
		return (-1);
	while (str[i])
		i++;
	return (i);
}

int	check_color(t_cub3D *cub, char **spl, char c)
{
	if (c == 'f')
	{
		if ((count_2d(spl) != 3) || cub->textures.f[0] == -1
			|| cub->textures.f[1] == -1 || cub->textures.f[2] == -1)
			return (1);
	}
	else
	{
		if ((count_2d(spl) != 3) || cub->textures.c[0] == -1
			|| cub->textures.c[1] == -1 || cub->textures.c[2] == -1)
			return (1);
	}
	return (0);
}

int	ft_f(t_cub3D *cub, char	*str, int count)
{
	int		i;
	int		p;
	char	**spl;

	i = 0;
	p = 0;
	if (count != 2 || !str)
		return (1);
	cub->textures.count++;
	while (str[++i])
		if (str[i] == ',')
			p++;
	if (p != 2)
		return (1);
	spl = ft_split(rm(str), ',');
	if (spl && *spl)
	{
		cub->textures.f[0] = ft_atoi_rgb(spl[0]);
		cub->textures.f[1] = ft_atoi_rgb(spl[1]);
		cub->textures.f[2] = ft_atoi_rgb(spl[2]);
	}
	if (check_color(cub, spl, 'f'))
		return (1);
	return (cub->textures.count_f++, 0);
}

int	ft_c(t_cub3D *cub, char	*str, int count)
{
	int		i;
	int		p;
	char	**spl;

	i = 0;
	p = 0;
	if (count != 2 || !str)
		return (1);
	cub->textures.count++;
	while (str[i])
		if (str[i++] == ',')
			p++;
	if (p != 2)
		return (1);
	spl = ft_split(rm(str), ',');
	if (spl && *spl)
	{		
		cub->textures.c[0] = ft_atoi_rgb(spl[0]);
		cub->textures.c[1] = ft_atoi_rgb(spl[1]);
		cub->textures.c[2] = ft_atoi_rgb(spl[2]);
	}
	if (check_color(cub, spl, 'c'))
		return (1);
	return (cub->textures.count_c++, 0);
}

void	player_position(t_cub3D *cub, char c, int x, int y)
{
	cub->flag++;
	cub->p_x = x;
	cub->p_y = y;
	cub->p_char = c;
	cub->map[y][x] = '0';
}
