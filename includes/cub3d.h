/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgadzhim <mgadzhim@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:37:37 by mgadzhim          #+#    #+#             */
/*   Updated: 2026/12/16 11:37:37 by mgadzhim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "libft.h"
# include "mlx.h"

# define WIN_W 1280
# define WIN_H 720
# define FOV_PLANE 0.66
# define MOVE_SPEED 3.0
# define ROT_SPEED 2.0
# define MARGIN 0.2
# define READ_SIZE 4096

typedef enum e_tex
{
	TEX_NO,
	TEX_SO,
	TEX_WE,
	TEX_EA
}	t_tex;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		w;
	int		h;
}	t_img;

typedef struct s_map
{
	char	*tex_path[4];
	int		floor;
	int		ceiling;
	char	**grid;
	int		width;
	int		height;
	int		px;
	int		py;
	char	pdir;
}	t_map;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	int		step_x;
	int		step_y;
	int		side;
	double	dist;
	int		line_h;
	int		start;
	int		end;
}	t_ray;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		tex[4];
	t_map		map;
	t_player	player;
	t_keys		keys;
	char		**lines;
	double		last_time;
}	t_game;

/* parsing (Track A) */
void	parse_file(t_game *g, char *path);
char	**read_lines(t_game *g, char *path);
int		parse_elements(t_game *g, char **lines);
int		parse_color(char *str);
void	parse_map(t_game *g, char **lines);
void	validate_map(t_game *g);

/* engine (Track B) */
void	init_mlx(t_game *g);
void	init_player(t_game *g);
void	set_hooks(t_game *g);
int		game_loop(t_game *g);
void	update_player(t_game *g, double dt);
void	render_frame(t_game *g);
void	put_pixel(t_img *img, int x, int y, int color);
void	cast_ray(t_game *g, t_ray *r, int x);
void	draw_column(t_game *g, t_ray *r, int x);

/* utils (shared) */
int		is_blank(char *line);
int		is_map_line(char *line);
char	*skip_spaces(char *s);
void	trim_end(char *s);
int		ends_with(char *s, char *suffix);
void	free_tab(char **tab);
void	error_exit(t_game *g, char *msg);
void	clean_exit(t_game *g, int status);

#endif
