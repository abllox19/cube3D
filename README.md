# cube3D

A raycasting engine in C: it reads a `.cub` scene file and renders a first-person view of a grid map in a window, one ray per screen column, with textured walls and coloured floor and ceiling.

Built as the 42 `cub3D` project, together with [@idioumas](https://github.com/idioumas).

## Features

- Raycasting with DDA, one ray per screen column (`src/raycasting.c`, `src/nrm_raycasting.c`)
- Textured walls: one XPM per side, set in the scene file with `NO`, `SO`, `WE`, `EA`
- Floor and ceiling colours from the `F` / `C` lines (RGB, 0-255)
- Movement with wall collision and a collision margin, so you slide along walls instead of going through them
- Map validation before rendering: the map has to be closed by walls, contain exactly one spawn point (`N`, `S`, `E` or `W`) and only known characters
- Clean exit on `ESC` and on window close, with all images, window and MLX context freed

## Requirements

- `cc` and `make`
- X11 development headers:

```sh
sudo apt install libx11-dev libxext-dev
```

- minilibX for Linux is bundled in `minilibx-linux/`, nothing to download

## Build

```sh
make
```

`make` builds `libft`, builds the bundled minilibX, then compiles and links the `Cub3D` binary.
Other rules: `make clean`, `make fclean`, `make re`.

## Run

```sh
./Cub3D maps/test.cub
```

The argument has to end in `.cub`. If the file is missing or the map is not valid, the program prints an error and exits.

## Scene file format

```
NO ./texture/cube.xpm
SO ./texture/cube.xpm
WE ./texture/cube.xpm
EA ./texture/cube.xpm

F 50,205,51
C 135,206,235

11111111111111111111111
10000000000000000000001
10000000000000000000001
10000000N00000000000001
10000000000000000000001
11111111111111111111111
```

- `NO` / `SO` / `WE` / `EA`: path to the wall texture for the north, south, west and east face
- `F`: floor colour, `C`: ceiling colour, as `R,G,B`
- Map: `1` is a wall, `0` is empty space, `N`/`S`/`E`/`W` is the player spawn and the direction they look at
- The map must be surrounded by walls

Two example maps are included: `maps/test.cub` and `maps/map.cub`.

## Controls

| Key | Action |
| --- | --- |
| `W` | move forward |
| `S` | move backward |
| `A` | strafe left |
| `D` | strafe right |
| `←` | rotate left |
| `→` | rotate right |
| `ESC` | quit |

## Project layout

```
include/        cub3D.h, the main structures
src/            parsing, raycasting, textures, movement, rendering
libft/          the 42 C library used by the project
minilibx-linux/ minilibX for Linux (X11), bundled so the project builds out of the box
texture/        XPM wall textures
maps/           example .cub scenes
```
