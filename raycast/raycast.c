/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:45:54 by nrais             #+#    #+#             */
/*   Updated: 2025/12/15 20:42:51 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

t_point single_ray(t_data *data, double angle)
{
    double rayDirX = cos(angle);
    double rayDirY = sin(angle);

    int mapX = (int)data->player.x;
    int mapY = (int)data->player.y;

    double deltaDistX = fabs(1 / rayDirX);
    double deltaDistY = fabs(1 / rayDirY);

    double sideDistX;
    double sideDistY;

    int stepX;
    int stepY;
    int hit = 0;
    int side;

    if (rayDirX < 0)
    {
        stepX = -1;
        sideDistX = (data->player.x - mapX) * deltaDistX;
    }
    else
    {
        stepX = 1;
        sideDistX = (mapX + 1.0 - data->player.x) * deltaDistX;
    }

    if (rayDirY < 0)
    {
        stepY = -1;
        sideDistY = (data->player.y - mapY) * deltaDistY;
    }
    else
    {
        stepY = 1;
        sideDistY = (mapY + 1.0 - data->player.y) * deltaDistY;
    }
    // DDA loop
    while (!hit)
    {
        if (sideDistX < sideDistY)
        {
            sideDistX += deltaDistX;
            mapX += stepX;
            side = 0;
        }
        else
        {
            sideDistY += deltaDistY;
            mapY += stepY;
            side = 1;
        }
        if (data->map[mapY][mapX] == '1')
            hit = 1;
    }
    t_point result;
    if (side == 0)
        result.x = (data->player.x + (sideDistX - deltaDistX) * rayDirX) * CELL;
    else
        result.x = (data->player.x + (sideDistY - deltaDistY) * rayDirX) * CELL;

    if (side == 0)
        result.y = (data->player.y + (sideDistX - deltaDistX) * rayDirY) * CELL;
    else
        result.y = (data->player.y + (sideDistY - deltaDistY) * rayDirY) * CELL;

	result.side= side;
    return result;
}

double distance(double x, double y)
{
    return(sqrt(pow(x * CELL, 2) + pow(y  * CELL, 2)));
}
void    cast_all_rays(t_data *data)
{
    double    start;
    double    step;
    double    ray_angle;
    t_point    hit;
    int        i;

    start = data->player.rotationAngle - (FOV / 2);
    step = FOV / WIDTH;
    i = 0;
    while (i < WIDTH)//num
    {
        ray_angle = start + i * step;
        hit = single_ray(data, ray_angle);
		// bresenham_alg o(data, data->player.x * CELL,  data->player.y *CELL, hit.x, hit.y, 0x00008B);
        data->rays[i].angle = ray_angle;
        data->rays[i].hitX = hit.x;
        data->rays[i].hitY = hit.y;
        data->rays[i].side = orientation(hit.side, i,data);
        data->rays[i].distance = sqrt(
            pow(hit.x - data->player.x * CELL, 2) +
            pow(hit.y - data->player.y * CELL, 2)
        );//chi blan hna
        if (data->rays[i].side == 'N' || data->rays[i].side == 'S')
            data->rays[i].wall_x = fmod(hit.x, CELL) / CELL;
        else
            data->rays[i].wall_x = fmod(hit.y, CELL) / CELL;
        i++;
    }
}

        // wx = fmod(hit.x, CELL);
        // wy = fmod(hit.y, CELL);
		
		