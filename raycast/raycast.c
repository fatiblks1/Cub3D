/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:45:54 by nrais             #+#    #+#             */
/*   Updated: 2025/12/16 20:07:10 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void dda_init(t_data *data, t_dda *var, double angle)
{
    var->dir_X = cos(angle);
    var->dir_Y = sin(angle);
    var->map_X = (int)data->player.x;
    var->map_Y = (int)data->player.y;
    var->delta_X = fabs(1 / var->dir_X);
    var->delta_Y = fabs(1 / var->dir_Y);
    var->sideDistX = 0;
    var->sideDistY = 0;
}

t_point hit_point(t_data *data, t_dda *var, int side)
{
    t_point hit;

    if (side == 0)
        hit.x = (data->player.x + (var->sideDistX - var->delta_X) * var->dir_X) * CELL;
    else
        hit.x = (data->player.x + (var->sideDistY - var->delta_Y) * var->dir_X) * CELL;

    if (side == 0)
        hit.y = (data->player.y + (var->sideDistX - var->delta_X) * var->dir_Y) * CELL;
    else
        hit.y = (data->player.y + (var->sideDistY - var->delta_Y) * var->dir_Y) * CELL;
	hit.side= side;
    return (hit);
    
}

int dda_loop(t_data *data, t_dda *var)
{
    int hit;
    int side;
    int stepX;
    int stepY;

    hit = 0;
    side = 0;
    if (var->dir_X < 0)
    {
        stepX = -1;//movement dir
        var->sideDistX = (data->player.x - var->map_X) * var->delta_X;//dist mn awal grid
    }
    else
    {
        stepX = 1;
        var->sideDistX = (var->map_X + 1.0 - data->player.x) * var->delta_X;
    }
    if (var->dir_Y < 0)
    {
        stepY = -1;
        var->sideDistY = (data->player.y - var->map_Y) * var->delta_Y;
    }
    else
    {
        stepY = 1;
        var->sideDistY = (var->map_Y + 1.0 - data->player.y) * var->delta_Y;
    }
    while (!hit)
    {
        if (var->sideDistX < var->sideDistY)
        {
            var->sideDistX += var->delta_X;
            var->map_X += stepX;
            side = 0;
        }
        else
        {
            var->sideDistY += var->delta_Y;
            var->map_Y += stepY;
            side = 1;
        }
        if (data->map[var->map_Y][var->map_X] == '1')
            hit = 1;
    }
    return (side);
}

t_point single_ray(t_data *data, double angle)
{
    t_dda var;
    int side ;
    
    dda_init(data, &var, angle);
    side = dda_loop(data, &var);
    return(hit_point(data, &var, side));
}

void	cast_all_rays(t_data *data)
{
	double	start;
	double	ray_angle;
	t_point	hit;
	int		i;

	start = data->player.rotationAngle - (FOV / 2);
	i = 0;
	while (i < WIDTH) // num
	{
		ray_angle = start + i * (FOV / WIDTH);
		hit = single_ray(data, ray_angle);
		bresenham_algo(data, data->player.x * CELL,  data->player.y *CELL, hit.x, hit.y, 0x00008B);
		data->rays[i].angle = ray_angle;
		data->rays[i].hitX = hit.x;
		data->rays[i].hitY = hit.y;
		data->rays[i].side = orientation(hit.side, i, data);
		data->rays[i].distance = get_distance(hit.x - data->player.x * CELL,
				hit.y - data->player.y * CELL);
		if (data->rays[i].side == 'N' || data->rays[i].side == 'S') // TEXTURES
			data->rays[i].wall_x = fmod(hit.x, CELL) / CELL;
		else
			data->rays[i].wall_x = fmod(hit.y, CELL) / CELL;
		i++;
	}
}
