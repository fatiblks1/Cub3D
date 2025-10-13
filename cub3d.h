/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 18:12:32 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/13 19:50:19 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <limits.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_gc
{
	void		*ptr;
	struct s_gc	*next;
}				t_gc;

typedef struct s_map_config
{
	char		*no;
	char		*so;
	char		*we;
	char		*ea;

	int			f;
	int			c;

	char		**map;
	int			width;
	int			height;

	int			x;
	int			y;
	char		direction;

}				t_map_config;

typedef struct s_check
{
	int			no;
	int			so;
	int			we;
	int			ea;
	int			f;
	int			c;
}				t_check;

// libft
int				ft_strlen(char *s);
int				ft_strcmp(char *s1, char *s2);
void			print_str(char *s);
char			*ft_strdup(char *s);
int				ft_atoi(char *str);
char			*trim_line(char *line);
int				is_num(char *num);
char			**ft_split(char *s, char c);
void	*ft_memset(void *pointer, int value, int count);
void	*ft_memcpy(void *dest, void *src, int n);

// parsing utils
int				count_dots(char *filename);
int				open_file(char *filename);
int				check_file(char *filename);
char			*get_word(char *s);
char			*get_path(char *line);
int				check_map(int fd, t_map_config *map_config);
int				is_map_char(char c);
int				check_in_map(t_map_config *map_config, int i, int j, int len);
int				check_mini_map(t_map_config *map_config);
int				check_mini_map1(t_map_config *map_config, int i,
					int *count_players, int len);
int				check_path(char *path);
int				check_color(char *color, int *value);
char			**add_line_to_map(int *height, char *line, char **map);
int				handel_map(char *line, t_map_config *map_config);
int				handel_map(char *line, t_map_config *map_config);
int				handel_directions_colors1(char *r, char *path, t_check *check,
					t_map_config *map_config);
int				handel_directions_colors(char *r, char *path, t_check *check,
					t_map_config *map_config);
int				line_parser(t_check *check, char *trimm,
					t_map_config *map_config, int *start_end);
void			initialize(t_check *check, int *start_end);

char			*get_next_line(int fd);
void			*gar_coll(int size, char flag);

#endif