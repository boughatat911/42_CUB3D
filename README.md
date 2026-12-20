# cub3D

A first-person view of a 2D maze, drawn with raycasting in C on the MLX42 graphics library.

![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white) ![MLX42](https://img.shields.io/badge/MLX42-333333?logo=opengl&logoColor=white) ![1337](https://img.shields.io/badge/1337-42%20Network-000000?logo=42&logoColor=white)

## Features

- Scene described in a `.cub` file: wall textures, floor and ceiling colours, map
- Raycasting with separate horizontal and vertical wall intersections
- A different PNG texture for north, south, east and west walls
- Movement and rotation with the keyboard

## Controls

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | move |
| Left and right arrows | turn |
| `Esc` | quit |

## Scene format

```
NO asset/Asset15.png
SO asset/Asset7.png
WE asset/Asset11.png
EA asset/Asset16.png
F 0,255,255
C 255,178,102

111111
100001
10N001
111111
```

`1` is a wall, `0` is floor, and `N`, `S`, `E` or `W` sets the player's start and direction.

## Build and run

Written for Linux. Requires a C compiler, CMake, Make and GLFW.

```bash
git clone https://github.com/boughatat911/42_CUB3D.git
cd 42_CUB3D
cmake -S MLX42 -B MLX42/build
cmake --build MLX42/build
make
./cub3D map.cub
```

Run it from the project root, because texture paths are relative. The Makefile builds with AddressSanitizer enabled.

## Project structure

```
cub3d.c, rey_casting.c, *_inter.c    rendering
draw3D.c, textures.c                 walls and textures
movePlayer.c                         input and movement
parsing/                             scene file parsing
tools/                               helpers
asset/                               textures
MLX42/                               graphics library (has its own licence)
```

## Authors

- [Naoufal Bougrine](https://github.com/boughatat911) ([nbougrin](https://profile.intra.42.fr/users/nbougrin))
- [ayameur](https://profile.intra.42.fr/users/ayameur)
