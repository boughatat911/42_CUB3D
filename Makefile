NAME = cub3d

SRC = utils.c cub3d.c rey_casting.c intersection.c textures.c \
		parsing/directions.c parsing/parsing.c\
		parsing/map.c  tools/tools1.c parsing/tools_1.c \
		# movePlayer.c \
# cub3d.c utils_gnl.c
OBJS = ${SRC:.c=.o}

CFLAGS = -O3 -ffast-math #-Wall -Werror -Wextra  #-Wall -Wextra -Werror

CC = cc -g3 -fsanitize=address

MLXLIB = MLX42/build/libmlx42.a
#/home/ayameur/MLX42/build/libmlx42.a
#/mnt/homes/ayameur/Desktop/MLX42/build/libmlx42.a

MLX_FLAGS = -lmlx -framework OpenGL -framework AppKit

GLFW = opt/glfw/lib

HEADER = cub3d.h

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLXLIB) -Iinclude -lglfw -lm -L$(GLFW) -o $(NAME)

%.o : %.c cub3d.h
	$(CC) $(CFLAGS) -c $< -o $@

clean :
		rm -rf $(OBJS)

fclean : clean
		rm -rf $(NAME)

re : fclean all



