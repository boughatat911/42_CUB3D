/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:36:16 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/12 12:34:58 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	ft_comparison(t_cub3D *cub, char *str, char *str_1, int i)
{
	if (!ft_strcmp(str, "NO"))
		cub->flag += ft_no(cub, str_1, i);
	else if (!ft_strcmp(str, "SO"))
		cub->flag += ft_so(cub, str_1, i);
	else if (!ft_strcmp(str, "WE"))
		cub->flag += ft_we(cub, str_1, i);
	else if (!ft_strcmp(str, "EA"))
		cub->flag += ft_ea(cub, str_1, i);
	else if (!ft_strcmp(str, "F"))
		cub->flag += ft_f(cub, str_1, i);
	else if (!ft_strcmp(str, "C"))
		cub->flag += ft_c(cub, str_1, i);
}

int	check_assets(t_cub3D *cub)
{
	if (cub->textures.count_n != 1)
		return (1);
	if (cub->textures.count_s != 1)
		return (1);
	if (cub->textures.count_w != 1)
		return (1);
	if (cub->textures.count_e != 1)
		return (1);
	if (cub->textures.count_f != 1)
		return (1);
	if (cub->textures.count_c != 1)
		return (1);
	return (0);
}

int	join_map(t_cub3D *cub, int fd, char *new)
{
	int	i;

	i = 0;
	while (new)
	{
		i++;
		cub->t_map = ft_strjoin2d(cub->t_map, new);
		new = get_next_line(fd);
	}
	return (i);
}

int	map_parsing(t_cub3D *cub, char *str)
{
	char	*new;
	char	**spl;
	int		i;

	cub->fd = open(str, O_RDONLY);
	if (cub->fd == -1)
		ft_malloc(0, FREE);
	new = get_next_line(cub->fd);
	while (new && !cub->flag && cub->textures.count != 6)
	{
		spl = ft_split(new, ' ');
		if (count_2d(spl) == 2)
			ft_comparison(cub, spl[0], spl[1], count_2d(spl));
		if (cub->flag != 0)
			return (close(cub->fd), 1);
		new = get_next_line(cub->fd);
	}
	if (check_assets(cub) || cub->flag != 0 || cub->textures.count != 6)
		return (close(cub->fd), 1);
	cub->t_map = NULL;
	i = 0;
	if (fille_map(cub, join_map(cub, cub->fd, new)))
		return (close(cub->fd), 1);
	return (close(cub->fd), 0);
}
