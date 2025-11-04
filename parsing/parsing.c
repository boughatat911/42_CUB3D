	#include "../cub3d.h"





void	ft_comparison(t_cub3D *cub, char *str, char *str_1, int i)
{
	if (!ft_strcmp(str, "NO"))
		cub->flag = ft_no(cub, str_1, i);
	else if (!ft_strcmp(str, "SO"))
		cub->flag = ft_so(cub, str_1, i);
	else if (!ft_strcmp(str, "WE"))
		cub->flag = ft_we(cub, str_1, i);
	else if (!ft_strcmp(str, "EA"))
		cub->flag = ft_ea(cub, str_1, i);
	else if (!ft_strcmp(str, "F"))
		cub->flag = ft_f(cub, str_1, i);
	else if (!ft_strcmp(str, "C"))
		cub->flag = ft_c(cub, str_1, i);
}

int parsing(t_cub3D *cub, char *str)
{
	char	*new;
	char	**spl;
	int		i;
	int		fd;

	fd = open(str, O_RDONLY);
	new = get_next_line(fd);
	// printf("[%s] || [%d]", new, count_2d(spl));
	// exit(0);
	while (new && !cub->flag && cub->textures.count != 6)
	{
		spl = ft_split(new, ' ');
		if (count_2d(spl) == 2)
			ft_comparison(cub, spl[0], spl[1], count_2d(spl));
		// return 1;
		// printf("[%d]", count_2d(spl));
		new = get_next_line(fd);
	}
	if (cub->flag == 1 || cub->textures.count != 6)
	return(1);
	cub->t_map = NULL;
	i = 0;
	while(new)
	{
		i++;
		cub->t_map = ft_strjoin2d(cub->t_map, new);
		new = get_next_line(fd);
	}
	if (fille_map(cub, i, str)) 
		return 1;
	return (0);
}
