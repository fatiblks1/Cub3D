/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 02:40:48 by nrais             #+#    #+#             */
/*   Updated: 2025/11/02 00:34:57 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

void draw_player(t_data *data)
{
	int px = (int)(data->player.x * 10);
	int py = (int)(data->player.y * 10);
	pixel_put(data, px, py, 0x000000);
}

void bresenham_algo(t_data *data, int x0, int y0, int x1, int y1, int color)
{
	int dx = abs(x1 - x0);
	int dy = abs(y1 - y0);
	int sx ;
	if (x0 < x1)
		sx =  1 ;
	else 
		sx = -1;
	int sy ;
	if (y0 < y1) 
		sy = 1 ;
	else 
		sy = -1;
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

void cast_rays(t_data *data) //problem : walls not properly detected in a certain range
{
	double ray_angle = -0.5;
	
	while (ray_angle < 0.5)
	{
		// double angle = ray_angle + atan2(data->player.dir_y, data->player.dir_x); //atan2(dirx, diry) gives the direction in radians example atanc2(1, 0) => is east 
		double ray_x = data->player.x;
		double ray_y = data->player.y;
		if(ray_y < 0 || ray_x < 0 )
			break; 
		// puts("ss");
		// while(1)
		// {
		// 	int map_x =(int)(ray_x + cos(angle) * 0.1);
		// 	int map_y =(int)(ray_y + sin(angle) * 0.1);
		// 	if(data->map[map_x][map_y] == '1')
		// 		break;
		// 	ray_x += cos(angle) *0.1;
		// 	ray_y += sin(angle) *0.1;
		// }
		while (data->map[(int)ray_y][(int)ray_x] != '1')
		{
			ray_x += cos(ray_angle + atan2(data->player.dir_y, data->player.dir_x)) * 0.01;// 0.01 stands for the step ya3ni chhllh mabin ray o the next wall 
			ray_y += sin(ray_angle + atan2(data->player.dir_y, data->player.dir_x)) * 0.01;
		}
		bresenham_algo(data, data->player.x * 10, data->player.y * 10, ray_x * 20, ray_y *20 , 0x00008B);
		ray_angle += 0.005;//bcchal knzid before the next ray is cast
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
	draw_player(data);
    cast_rays(data);
}

