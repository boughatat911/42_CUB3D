/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   directions.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:36:22 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/11 09:27:22 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	ft_no(t_cub3D *cub, char *str, int count)
{
	if (count != 2)
		return (1);
	cub->textures.path_north = str;
	cub->textures.count++;
	cub->textures.count_n++;
	return (0);
}

int	ft_so(t_cub3D *cub, char	*str, int count)
{
	if (count != 2)
		return (1);
	cub->textures.path_south = str;
	cub->textures.count++;
	cub->textures.count_s++;
	return (0);
}

int	ft_we(t_cub3D *cub, char	*str, int count)
{
	if (count != 2)
		return (1);
	cub->textures.path_west = str;
	cub->textures.count++;
	cub->textures.count_w++;
	return (0);
}

int	ft_ea(t_cub3D *cub, char	*str, int count)
{
	if (count != 2)
		return (1);
	cub->textures.path_east = str;
	cub->textures.count++;
	cub->textures.count_e++;
	return (0);
}
