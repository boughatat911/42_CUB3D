NAME = cub3D

SRC = cub3d.c rey_casting.c horizontal_inter.c textures.c \
		parsing/directions.c  parsing/parsing_1.c parsing/parsing_2.c\
		parsing/map.c  parsing/tools_1.c tools/ft_malloc.c tools/tools_1.c tools/tools_2.c tools/tools_3.c tools/tools_4.c tools/tools_5.c \
		movePlayer.c vertical_inter.c draw3D.c \

OBJS = ${SRC:.c=.o}

CFLAGS =  -Wall -Werror -Wextra  -O3 -ffast-math -g3 -fsanitize=address

CC = cc

MLXLIB = MLX42/build/libmlx42.a

MLX_FLAGS = -lmlx -framework OpenGL -framework AppKit

HEADER = cub3d.h

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLXLIB) -Iinclude -lglfw -lm -o $(NAME)

%.o : %.c cub3d.h
	$(CC) $(CFLAGS) -c $< -o $@

clean :
		rm -rf $(OBJS)

fclean : clean
		rm -rf $(NAME)

re : fclean all
