/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:42:18 by nrais             #+#    #+#             */
/*   Updated: 2025/12/20 01:36:39 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	bresenham_algo(t_data *data, int x0, int y0, int x1, int y1, int color)
{
	int	dx;
	int	dy;
	int	sx;
	int	sy;
	int	err;
	int	e2;

	dx = abs(x1 - x0);
	dy = abs(y1 - y0);
	if (x0 < x1)
		sx = 1;
	else
		sx = -1;
	if (y0 < y1)
		sy = 1;
	else
		sy = -1;
	err = dx - dy;
	while (1)
	{
		if (x0 >= 0 && x0 < WIDTH && y0 >= 0 && y0 < HEIGHT)
			pixel_put(data, x0, y0, color);
		if (x0 == x1 && y0 == y1)
			break ;
		e2 = 2 * err;
		if (e2 > -dy)
		{
			err -= dy;
			x0 += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			y0 += sy;
		}
	}
}

double	normalize_angle(double angle)
{
	while (angle < 0)
		angle += 2 * M_PI;
	while (angle >= 2 * M_PI)
		angle -= 2 * M_PI;
	return (angle);
}

void	background(t_data *data, t_map_config *config)
{
	int x, y;
	(void)config;
	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				pixel_put(data, x, y, data->config.c);
			else
				pixel_put(data, x, y, data->config.f);
			x++;
		}
		y++;
	}
}

double	get_distance(double x, double y)
{
	return (sqrt(pow(x, 2) + pow(y, 2)));
}

void	check_side(t_data *data, t_dda *var)
{
	if (var->dir_x < 0)
	{
		var->step_x = -1;                                             
			// movement dir
		var->side_dist_x = (data->player.x - var->map_x) * var->delta_x;
			// dist mn awal grid
	}
	else
	{
		var->step_x = 1;
		var->side_dist_x = (var->map_x + 1.0 - data->player.x) * var->delta_x;
	}
	if (var->dir_y < 0)
	{
		var->step_y = -1;
		var->side_dist_y = (data->player.y - var->map_y) * var->delta_y;
	}
	else
	{
		var->step_y = 1;
		var->side_dist_y = (var->map_y + 1.0 - data->player.y) * var->delta_y;
	}
}
