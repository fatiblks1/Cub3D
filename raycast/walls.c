/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:40:30 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 23:01:55 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

double	correct_distortion(t_data *data, int i)
{
	return (data->rays[i].distance * cos(data->rays[i].angle
			- data->player.rotation_angle));
}

double	find_wall_height(t_data *data, int i)
{
	double	height;
	double	dist_proj_plane;

	dist_proj_plane = (WIDTH / 2) / tan(data->fov / 2);
	height = dist_proj_plane / correct_distortion(data, i);
	return (height);
}

t_texture	*get_wall_texture(t_data *data, int x, int *tex_x)
{
	t_texture	*tex;

	if (data->rays[x].side == 'N')
		tex = &data->tex_no;
	else if (data->rays[x].side == 'S')
		tex = &data->tex_so;
	else if (data->rays[x].side == 'E')
		tex = &data->tex_ea;
	else
		tex = &data->tex_we;
	*tex_x = (int)(data->rays[x].wall_x * tex->width);
	if (*tex_x < 0)
		*tex_x = 0;
	if (*tex_x >= tex->width)
		*tex_x = tex->width - 1;
	return (tex);
}

void	draw_wall_column(t_data *data, int x, t_texture *tex, int tex_x)
{
	int				y;
	double			step;
	double			tex_pos;
	int				tex_y;
	unsigned int	*tp;

	step = (double)tex->height / data->wall_height;
	tex_pos = (data->start - (HEIGHT - data->wall_height) / 2) * step;
	y = data->start;
	tp = (unsigned int *)tex->addr;
	while (y < data->end)
	{
		tex_y = (int)tex_pos;
		tex_pos += step;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		pixel_put(data, x, y, tp[tex_y * tex->width + tex_x]);
		y++;
	}
}

void	render_wall(t_data *data)
{
	int			x;
	int			tex_x;
	t_texture	*tex;

	x = 0;
	while (x < WIDTH)
	{
		data->wall_height = find_wall_height(data, x);
		data->start = (HEIGHT / 2) - (data->wall_height / 2);
		data->end = (HEIGHT / 2) + (data->wall_height / 2);
		if (data->start < 0)
			data->start = 0;
		if (data->end >= HEIGHT)
			data->end = HEIGHT - 1;
		tex = get_wall_texture(data, x, &tex_x);
		draw_wall_column(data, x, tex, tex_x);
		x++;
	}
}
