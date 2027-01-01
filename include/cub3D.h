/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoumare <asoumare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 20:11:47 by asoumare          #+#    #+#             */
/*   Updated: 2025/06/23 19:47:41 by asoumare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H
# define TEX_WIDTH 64
# define TEX_HEIGHT 64
# define NUM_TEXTURES 4
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/uio.h>
# include <unistd.h>
# include <math.h>
# include "../minilibx-linux/mlx.h"
# include "../minilibx-linux/mlx_int.h"
# include "../libft/libft.h"

/*      test        */

typedef struct s_int
{
	int	y;
	int	x;
	int	a;
	int	b;
	int	img_width;
	int	img_height;
}			t_int;

typedef struct s_tex
{
	int		line_height;
	double	tex_pos;
	int		tex_x;
	int		tex_y;
	int		tex_id;
}t_tex;

typedef struct s_stock
{
	int				width;
	int				height;
	int				step_line;
	char			vue;
	char			*texture_top;
	char			*texture_bot;
	char			*texture_nord;
	char			*texture_sud;
	char			*texture_est;
	char			*texture_ouest;
	void			*mlx_ptr;
	void			*win_ptr;
	void			*img_ptr;
	char			**map;
	char			mapx[24][24];
	double			posx;
	double			posy;
	double			dir_x;
	double			dir_y;
	double			plane_x;
	double			plane_y;
	void			*img;
	int				endian;
	int				keys[256];
	int				j_x;
	int				j_y;
	char			*img_data;
	int				bpp;
	int				line_length;
	void			*img_addr;
	int				key_w;
	int				key_a;
	int				key_s;
	int				key_d;
	int				key_left;
	int				key_right;
	double			move_speed;
	double			rot_speed;
	int				screen_width;
	int				screen_height;
	double			camera_x;
	double			ray_dir_x;
	double			ray_dir_y;
	int				map_x;
	int				map_y;
	double			delta_dist_x ;
	double			delta_dist_y;
	double			side_dist_x;
	double			side_dist_y;
	int				step_x;
	int				step_y;
	int				hit;
	int				side;
	int				draw_start;
	int				draw_end;
	void			*textures[4];
	int				*texture_data[4];
	int				tex_width;
	int				tex_height;
	double			perp_wall_dist;
	int				size_array_row;
	int				size_array_col;
	unsigned int	floor_color;
	unsigned int	ciel_color;
	double			collision_margin;
	double			*z_buffer;
	int				tex_x;
	double			wall_x;
	double			step;
	double			tex_pos;
	int				line_height;
	int				o_start;
	int				o_end;
}					t_stock;

/*      check map       */

void	map_rec(t_stock *slack);
int		check_map(char *av);
int		find_pnj(char **map, char c);
int		check_lettre_plus(char **map, int len);
int		close_window(t_stock *slack);
void	check_imgs(t_stock *slack);

/*      check map utils       */

int		check_wall_line(char *line, int num);
int		check_map(char *av);
int		check_wall_col(char *line, int num);
int		check_air_map(char *line, int check);
char	**test_map(int len, int fd);
void	init_map(char *av, t_stock *slack);
int		cont_line(int fd, t_stock *slack);

/*      check obj           */

void	check_dir(char **map, int x, int c);
int		find_obj(char **map, int obj, int len);
int		check_lettre(char **map, int len, char *lettre);
void	free_map(char **map);

/*		check texture		*/

int		is_texture(char *str, t_stock *slack);
int		esc_window(t_stock *intel);
void	load_textures(t_stock *intel);
void	draw_texture_line(t_stock *intel, int x, int tex_id);
int		get_texture_id(t_stock *intel);

/*      make map            */

void	draw_image(t_stock *slack, void *win_ptr, void *img, char target);
void	make_air(t_stock *slak, void *win_ptr);
void	make_wall(t_stock *slak, void *win_ptr);
void	make_pnj(t_stock *slak, void *win_ptr);
void	make_exit(t_stock *slak, void *win_ptr);
void	load_images(t_stock *slack);

/*      actu map			*/

void	actu_map(t_stock *slak, void *win_ptr);

/*		key					*/

int		key_press(int keycode, void *param);
void	mouv(t_stock *slack, char c);
int		quit(t_stock *slack, int i);

/*      utils       		*/

int		return_fd(int fd, int step);
size_t	ft_count_words(char **map);
void	ft_free_texture(t_stock *slack);
void	ft_free_tab(char **tab);
void	init_slacks(t_stock **slack);
int		sup_main(char *av);
size_t	ft_count_words(char **words);
int		col_cmp(char **map, int obj);
int		line_cmp(char **map, int obj);
void	place_joueur(char **map, int len, t_stock *slack);
int		ordonnee(char *av);
int		strlen_tab(char **tab);
int		abscisses(char *av);
void	make_coin(t_stock *slack, void *win_ptr);
void	free_images(t_stock *slack);
size_t	ft_strlen(const char *str);
char	*get_next_line(int fd);
void	run(t_stock *intel);
void	ini_direction(t_stock *intel, char dir);
void	find_player(t_stock *intel);
void	raycasting(t_stock *intel);
/* move*/
void	move_forward(t_stock *intel);
void	move_backward(t_stock *intel);
void	move_left(t_stock *intel);
void	move_right(t_stock *intel);
void	rotate_left(t_stock *intel);
void	rotate_right(t_stock *intel);
int		update(t_stock *intel);
/*rgb convert*/
int		is_valid_rgb(t_stock *intel, char *rgb);
int		error_game(t_stock *intel, char *error);
/*raycasting utils*/
void	params_line(t_stock *intel);
void	nrm_init_dda(t_stock *intel);
/*textures utils*/
void	nrm_get_pcolor_in_texture(t_stock *intel, unsigned int
			*img, t_tex texs, int x);
void	nrm_check_side(t_stock *intel, int *tex_x);
void	replace_space(t_stock *slack, int len);
char	*remplit_ligne(const char *s1, size_t len);
void	rectangle(t_stock *slack, int len);

#endif