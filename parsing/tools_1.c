#include "../cub3d.h"

int count_2d(char **str)
{
	int	i;

	i = 0;
	if (!str || !*str)
		return (-1);
	while (str[i])
	{
		// printf("|>>[%s]||>>[%d]\n", str[i], i);
		i++;

	}
	// printf("|>>[%d]\n", i);
	// exit(0);
	return (i);
}
