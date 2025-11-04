#include "../cub3d.h"

void print_map(char **map)
{
	int i = 0;
	while (map[i])
    {
        int j = 0;
        while (map[i][j])
        {
            printf("%c", map[i][j]);
            /* code */
            j++;
        }
        printf("\n");
        
        /* code */
        i++;
    }
}
int fille_map(t_cub3D *cub, int height, char *str)
{
	int		width;
	int		y;
	int		len;
	int		x;

	width = get_max_width(cub->t_map);
	// printf(">>%d\n", width);
	y = 0;
	cub->map = malloc(sizeof(char *) * (height + 1));
	cub->width = width;
	while (y < height)
	{
		len = ft_strlen(cub->t_map[y]);
		cub->map[y] = malloc(len + 1);
		x = 0;
		while (x < len)
		{
			if (pl_pos(cub, y, x))
				return (1);
			x++;
		}
		cub->map[y++][x] = '\0';
	}
	cub->map[height] = NULL;
	
	if (cub->flag != 1)
		return (1);
	// printf("1111111111*********55***\n");

	if (map_check(cub->map))
		return (1);
	return (0);
}

int trim_line_length(char *line)
{
	int len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t'))
		len--;
	return len;
}

int get_max_width(char **lines)
{
	int	max;
	int	i;
	int	len;

	max = 0;
	i = 0;
	// print_map(lines);

	// exit(0);
	while (lines[i])
	{
		// len = trim_line_length(lines[i]);
		len = ft_strlen(lines[i]);
		if (len > max)
			max = len;
		i++;
	}
	return max;
}

// int map_check(char **map)
// {
// 	int	i;
// 	int	j;

// 	j = 0;
// 	while(map[j])
// 	{
// 		i = 0;
// 		while(map[j][i])
// 		{
// 			if (map[j][i] == '0')
// 			{
// 				if (!ft_strchr("01", map[j][i - 1]))
// 					return (1);
// 				else if (!ft_strchr("01", map[j][i + 1]))
// 					return (1);
// 				else if (!ft_strchr("01", map[j - 1][i]))
// 					return (1);
// 				else if (!ft_strchr("01", map[j + 1][i]))
// 					return (1);
// 			}
// 			i++;
// 		}
// 		j++;
// 	}
// 	return 0;
// }
int	map_check(char **map)
{
	int	i;
	int	j;
	int	height;
	int	width;

	if (!map || !*map)
		return (1);
	
	// Compute height
	height = 0;
	while (map[height])
		height++;
	if (height == 0)
		return (1);
	// print_map(map);
	j = 0;
	while (j < height)
	{
		width = 0;
		while (map[j][width])
			width++;
	// printf("*********************************\n");
		// print_map(map);
		
		// if (width == 0)
		// 	return (1);
	// printf("*********************************\n");
	// exit(0);

		i = 0;
		while (i < width)
		{
			if (map[j][i] == '0' || map[j][i] == 'N' || map[j][i] == 'S'
				|| map[j][i] == 'E' || map[j][i] == 'W')
			{
				// Check up
				printf("[%d][%d]\n", j - 1,i);
				if (j == 0 || map[j - 1][i] == '\0' || !ft_strchr("01NSEWP", map[j - 1][i]))
					return (1);
				// Check down
				if (j == height - 1 || map[j + 1][i] == '\0' || !ft_strchr("01NSEWP", map[j + 1][i]))
					return (1);
				// Check left
				if (i == 0 || map[j][i - 1] == '\0' || !ft_strchr("01NSEWP", map[j][i - 1]))
					return (1);
				// Check right
				if (i == width - 1 || map[j][i + 1] == '\0' || !ft_strchr("01NSEWP", map[j][i + 1]))
					return (1);
			}
			i++;
		}
		j++;
	}
	return (0);
}

void	player_position(t_cub3D *cub, char c, int x, int y)
{
	cub->flag++;
	cub->p_x = x;
	cub->p_y = y;
	cub->p_char = c;
	cub->map[y][x] = '0'; 
}

int pl_pos(t_cub3D *cub, int y, int x)
{
	if(cub->t_map[y][x] != '\n')
	{
		cub->map[y][x] = cub->t_map[y][x];
		if (ft_strchr("NSEWP", cub->t_map[y][x]))
			player_position(cub, cub->t_map[y][x], x, y);
		else if (!ft_strchr("NSEWP01 ", cub->t_map[y][x]))
			return (1);
	}
	else
		cub->map[y][x] = ' ';
	return (0);
}
