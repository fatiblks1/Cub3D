/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:45:54 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 03:03:45 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"


void	dda_init(t_data *data, t_dda *var, double angle)
{
	var->dir_x = cos(angle);
	var->dir_y = sin(angle);
	var->map_x = (int)data->player.x;
	var->map_y = (int)data->player.y;
	var->delta_x = fabs(1 / var->dir_x);
	var->delta_y = fabs(1 / var->dir_y);
	var->side_dist_x = 0;
	var->side_dist_y= 0;
	var->step_x = 0;
	var->step_y = 0;
}

t_point	hit_point(t_data *data, t_dda *var, int side)
{
	t_point	hit;

	if (side == 0)
		hit.x = (data->player.x + (var->side_dist_x - var->delta_x) * var->dir_x);
	else
		hit.x = (data->player.x + (var->side_dist_y - var->delta_y) * var->dir_x);
	if (side == 0)
		hit.y = (data->player.y + (var->side_dist_x - var->delta_x) * var->dir_y);
	else
		hit.y = (data->player.y + (var->side_dist_y - var->delta_y) * var->dir_y);
	hit.side = side;
	return (hit);
}

int	dda_loop(t_data *data, t_dda *var)
{
	int	hit;
	int	side;

	(hit = 0) && (side = 0);
	check_side(data, var);
	while (!hit)
	{
		if (var->side_dist_x < var->side_dist_y)
		{
			var->side_dist_x += var->delta_x;
			var->map_x += var->step_x;
			side = 0;
		}
		else
		{
			var->side_dist_y += var->delta_y;
			var->map_y += var->step_y;
			side = 1;
		}
		if(check_bounds(data, var) == 1)
			hit = 1;
		else if (data->map[var->map_y][var->map_x] == '1')
			hit = 1;
	}
	return (side);
}

t_point	single_ray(t_data *data, double angle)
{
	t_dda	var;
	int		side;

	dda_init(data, &var, angle);
	side = dda_loop(data, &var);
	return (hit_point(data, &var, side));
}

void	cast_all_rays(t_data *data)
{
	double	start;
	double	ray_angle;
	t_point	hit;
	int		i;

	start = data->player.rotation_angle - (FOV / 2);
	i = 0;
	while (i < WIDTH)
	{
		ray_angle = start + i * (FOV / WIDTH);
		hit = single_ray(data, ray_angle);
		// bresenham_algo(data, data->player.x * CELL,  data->player.y *CELL, hit.x * CELL, hit.y *CELL, 0x00008B);
		data->rays[i].angle = ray_angle;
		data->rays[i].hitx = hit.x;
		data->rays[i].hity = hit.y;
		data->rays[i].side = orientation(hit.side, i, data);
		data->rays[i].distance = get_distance(hit.x - data->player.x,
				hit.y - data->player.y);
		if (data->rays[i].side == 'N' || data->rays[i].side == 'S')
			data->rays[i].wall_x = hit.x - floor(hit.x);
		else
			data->rays[i].wall_x = hit.y - floor(hit.y);
		i++;
	}
}
