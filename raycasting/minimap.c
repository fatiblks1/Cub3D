/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 02:40:48 by nrais             #+#    #+#             */
/*   Updated: 2025/10/24 02:47:19 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

void bresenham_algo(t_data *data, int x0, int y0, int x1, int y1, int color)
{
	int dx = abs(x1 - x0);
	int dy = abs(y1 - y0);
	int sx = (x0 < x1) ? 1 : -1;
	int sy = (y0 < y1) ? 1 : -1;
	int err = dx - dy;

	while (1)
	{
		pixel_put(data, x0, y0, color);
		if (x0 == x1 && y0 == y1)
			break;
		int e2 = 2 * err;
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

void cast_rays(t_data *data)
{
	double ray_angle = -0.5; // -30 degrees
	while (ray_angle < 0.5)  // +30 degrees
	{
		double ray_x = data->player.x;
		double ray_y = data->player.y;

		while (data->map[(int)ray_y][(int)ray_x] != '1')
		{
			ray_x += cos(ray_angle + atan2(data->player.dir_y, data->player.dir_x)) * 0.1;
			ray_y += sin(ray_angle + atan2(data->player.dir_y, data->player.dir_x)) * 0.1;
		}
		bresenham_algo(data, data->player.x * 10, data->player.y * 10, ray_x * 10, ray_y * 10, 0xFF0000);
		ray_angle += 0.05;
	}
}
void minimap(t_data *data)
{
    int x;
    int y;
    int i;
    int j;
    int color ;

    y = 0;
    while(data->map[y])
    {
        x = 0;
        while(data->map[y][x])
        {
            if (data->map[y][x] == '1')
                color = 0x808080;
            else
                color = 0xFFFFFF;
            i = 0;
            while( i < 20 )
            {
                j = 0;
                while( j < 20 )
                {
                    pixel_put(data, x * 20 + j, y * 20 + i, color);
                    j++;
                }
                i++;
            }
            x++;
        }
        y++;
    }
    cast_rays(data);
}

