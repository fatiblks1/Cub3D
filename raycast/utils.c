/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:42:18 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 00:08:54 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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
		var->side_dist_x = (var->map_x + 1 - data->player.x) * var->delta_x;
	}
	if (var->dir_y < 0)
	{
		var->step_y = -1;
		var->side_dist_y = (data->player.y - var->map_y) * var->delta_y;
	}
	else
	{
		var->step_y = 1;
		var->side_dist_y = (var->map_y + 1 - data->player.y) * var->delta_y;
	}
}

int check_bounds(t_data *data, t_dda *var)
{
	if(var->map_y < 0 || var->map_y >= data->config.height || var->map_x < 0 || var->map_x >= data->config.width || data->map[var->map_y][var->map_x] == ' ')
		return (1);
	return (0);
}