/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 04:11:58 by nrais             #+#    #+#             */
/*   Updated: 2025/11/22 06:11:06 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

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

void draw_player(t_data *data, int xc, int yc, int r, int color)
{
	int y = -r;
	int x ;
	
    while(y <= r)
    {
		x = -r;
        while(x <= r)
        {
            if (x * x + y * y <= r * r)
                pixel_put(data, xc + x, yc + y, color);
			x++;
        }
		y++;
    }
}
void single_ray(t_data *data ,double ray_angle)
{   
    double ray_x = data->player.x; 
    double ray_y = data->player.y;
    double step = 0.05;
    
    while(data->map[(int)ray_y][(int)ray_x] != '1')
    {
        ray_x += cos(ray_angle) * step;
        ray_y += sin(ray_angle) * step;
    }
    int px = data->player.x * CELL;
    int py = data->player.y * CELL;
    int dx = ray_x *CELL;
    int dy = ray_y *CELL;// hdchi kaml scalling
    bresenham_algo(data, px, py, dx, dy,  0x00008B);
}
void cast_all_rays(t_data *data)
{
    double start = data->player.rotationAngle - ( FOV  / 2);
    double step = FOV / WIDTH;
    double ray_angle;
    int i =0;
    
    while( i < WIDTH)
    {
        ray_angle = start + i * step ;
        single_ray(data, ray_angle);
        //store ray in strcut 
        i++;
    }
}

void display_map(t_data *data)//player hit borders segfaul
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
                color = 0x006400;
            else
                color = 0xFFFFFF;
            i = 0;
            while( i < CELL )
            {
                j = 0;
                while( j < CELL )
                {
                    pixel_put(data, x * CELL + j, y * CELL + i, color);
                    j++;
                }
                i++;
            }
            x++;
        }
        y++;
    }
	draw_player(data, data->player.x * CELL, data->player.y * CELL, 2, 0xFF0000);
    cast_all_rays(data);
}
