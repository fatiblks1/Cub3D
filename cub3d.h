/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 18:12:32 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/22 23:00:20 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <mlx.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define BUFFER_SIZE 1337

# define TITLE "cub3D"
# define WIDTH 1400
# define HEIGHT 1000
# define CELL 10

# define ESC 53
# define CLOSE_BUTTON 17

# define FORWARD 13
# define BACK 1
# define LEFT 0
# define RIGHT 2
# define M_SENSE 0.001

typedef struct s_gc
{
	void			*ptr;
	struct s_gc		*next;
}					t_gc;

typedef struct s_map_config
{
	char			*no;
	char			*so;
	char			*we;
	char			*ea;

	int				f;
	int				c;

	char			**map;
	int				width;
	int				height;

	int				x;
	int				y;
	char			direction;

}					t_map_config;

typedef struct s_check
{
	int				no;
	int				so;
	int				we;
	int				ea;
	int				f;
	int				c;

	int				start_end[2];
}					t_check;

typedef struct s_player
{
	double			x;
	double			y;
	double			speed;
	double			rot_speed;
	double			dir_x;
	double			dir_y;
	double			rotation_angle;

}					t_player;

typedef struct s_point
{
	double			x;
	double			y;
	int				side;
}					t_point;

typedef struct s_rays
{
	double			angle;
	double			distance;
	double			hitx;
	double			hity;
	char			side;
	double			wall_x;

}					t_rays;

typedef struct s_texture
{
	void			*img;
	char			*addr;
	int				width;
	int				height;
	int				bpp;
	int				line_size;
	int				endian;
}					t_texture;

typedef struct s_dda
{
	double			dir_x;
	double			dir_y;
	int				map_x;
	int				map_y;
	double			delta_x;
	double			delta_y;
	double			side_dist_x;
	double			side_dist_y;
	int				step_x;
	int				step_y;

}					t_dda;

typedef struct s_data
{
	void			*window;
	void			*mlx;
	void			*img;
	void			*addr;
	int				bpp;
	int				line_size;
	int				endian;
	char			**map;
	double			fov;
	t_player		player;
	t_rays			rays[WIDTH];
	t_map_config	config;
	int				start;
	int				end;
	double			wall_height;
	t_texture		tex_no;
	t_texture		tex_so;
	t_texture		tex_we;
	t_texture		tex_ea;
}					t_data;

int					ft_strcmp(char *s1, char *s2);
void				print_str(char *s);
char				*ft_strdup(char *s);
int					ft_atoi(char *str);
char				*trim_line(char *line);
int					is_num(char *num);
char				**ft_split(char *s, char c);
void				*ft_memset(void *pointer, int value, int count);
void				*ft_memcpy(void *dest, void *src, int n);

int					count_dots(char *filename);
int					open_file(char *filename);
int					check_file(char *filename);
char				*get_word(char *s);
char				*get_path(char *line);
int					check_map(int fd, t_map_config *map_config);
int					is_map_char(char c);
int					check_in_map(t_map_config *map_config, int i, int j,
						int len);
int					check_mini_map(t_map_config *map_config);
int					check_mini_map1(t_map_config *map_config, int i,
						int *count_players, int len);
int					check_path(char *path);
int					check_color(char *color, int *value);
char				**add_line_to_map(int *height, char *line, char **map);
int					handel_map(char *line, t_map_config *map_config);
int					handel_directions_colors1(char *r, char *path,
						t_check *check, t_map_config *map_config);
int					handel_directions_colors(char *r, char *path,
						t_check *check, t_map_config *map_config);
int					line_parser(t_check *check, char *trimm,
						t_map_config *map_config);
void				initialize(t_check *check);
char				*trimi_l9dam(char *s);
int					check_line(char *line);

void				load_textures(t_data *data);

char				*get_next_line(int fd);
char				*ft_strjoin(char *s1, char *s2);
char				*ft_substr(char *s, int start, int len);
int					ft_strlen(char *str);
int					ft_find(char *s, int c);
void				*gar_coll(int size, char flag);

int					key_hook(int keycode, t_data *data);
int					key_released(int keycode, t_data *data);
int					close_window(t_data *data);
int					init_window(t_data *data, t_map_config *t_map_config);
void				init_player(t_data *data, t_map_config *s_map_config);
void				pixel_put(t_data *data, int x, int y, int color);
double				normalize_angle(double angle);
void				background(t_data *data, t_map_config *config);
void				render_wall(t_data *data);
void				cast_all_rays(t_data *data);
int					game(t_data *data, t_map_config *config);
char				orientation(int side, int i, t_data *data);
double				get_distance(double x, double y);
void				check_side(t_data *data, t_dda *var);
int					mouse_move(int x, int y, void *param);
int					check_bounds(t_data *data, t_dda *var);
void				dda_init(t_data *data, t_dda *var, double angle);
t_point				hit_point(t_data *data, t_dda *var, int side);
int					dda_loop(t_data *data, t_dda *var);

#endif
