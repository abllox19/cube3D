# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: idioumas <idioumas@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/02/26 18:59:38 by asoumare          #+#    #+#              #
#    Updated: 2025/06/21 13:15:15 by idioumas         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler and flags
CC      = cc
CFLAGS  = -g3 -Wall -Wextra -Werror -fPIE

# Paths
SRC_PATH    = src/
OBJ_PATH    = obj/
MLX_PATH    = minilibx-linux/
LIBFT_PATH  = libft/

# Libraries
MLX         = $(MLX_PATH)libmlx.a
LIBFT       = $(LIBFT_PATH)libft.a

# Includes and linking
IFLAGS      = -I$(MLX_PATH) -Iinclude -I$(LIBFT_PATH)
LFLAGS      = -L$(MLX_PATH) -lmlx -lXext -lX11 -lm

# Executable
NAME        = Cub3D

# Source files
SRC = main.c \
      check_texture.c run.c init_dir_player.c raycasting.c \
      check_map.c check_map_utils.c check_obj.c draw_img.c init_map.c \
      key.c mouv.c utils.c textures.c clean_intels.c nrm_raycasting.c \
      nrm_textures.c mouv_next.c rgb_convert.c utils_next.c texture_utils.c

# Build object file list
SRCS = $(addprefix $(SRC_PATH), $(SRC))
OBJS = $(addprefix $(OBJ_PATH), $(SRC:.c=.o))

# Default rule
all: $(OBJ_PATH) $(LIBFT) $(NAME)

# Create object directory
$(OBJ_PATH):
	mkdir -p $(OBJ_PATH)

# Object file compilation
$(OBJ_PATH)%.o: $(SRC_PATH)%.c
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

# Final binary linking
$(NAME): $(OBJS)
	$(MAKE) -C $(MLX_PATH)
	$(CC) $(OBJS) $(LIBFT) $(MLX) $(LFLAGS) -o $(NAME)

# Build libft
$(LIBFT):
	$(MAKE) -C $(LIBFT_PATH)

# Clean object files
clean:
	$(RM) $(OBJS)
	@rmdir $(OBJ_PATH) 2> /dev/null || true
	$(MAKE) -C $(LIBFT_PATH) clean

# Clean all generated files
fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_PATH) fclean

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
