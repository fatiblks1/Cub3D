/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 23:07:17 by nrais             #+#    #+#             */
/*   Updated: 2025/11/02 00:53:06 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

void	draw_vertical_line(t_data *data, int x, int start, int end, int color)
{
	int y;

	if (start < 0) start = 0;
	if (end >= HEIGHT) end = HEIGHT - 1;

	y = start;
	while (y <= end)
	{
		pixel_put(data, x, y, color);
		y++;
	}
}

void dda(t_data *data, int x, double ray_dir_x, double ray_dir_y)//not accurate
{
    int pos_x = (int)data->player.x;
    int pos_y = (int)data->player.y;//player pos
    double delta_dist_x = fabs(1 / ray_dir_x);//fabs is abs for floats
    double delta_dist_y = fabs(1 / ray_dir_y);//hadi t9d tkon 0
    int step_x, step_y;
    double side_dist_x, side_dist_y;
    int hit = 0;
    int side; // 0 absis, 1 ordonee

    if (ray_dir_x < 0)
    {
        step_x = -1;
        side_dist_x = (data->player.x - pos_x) * delta_dist_x;
    }
    else
    {
        step_x = 1;
        side_dist_x = (pos_x + 1.0 - data->player.x) * delta_dist_x;
    }
    if (ray_dir_y < 0)
    {
        step_y = -1;
        side_dist_y = (data->player.y - pos_y) * delta_dist_y;
    }
    else
    {
        step_y = 1;
        side_dist_y = (pos_y + 1.0 - data->player.y) * delta_dist_y;
    }
    // dda loop
    while (hit == 0)
    {
        if (side_dist_x < side_dist_y)
        {
            side_dist_x += delta_dist_x;
            pos_x += step_x;
            side = 0;
        }
        else
        {
            side_dist_y += delta_dist_y;
            pos_y += step_y;
            side = 1;
        }
        if (data->map[pos_y][pos_x] == '1')
            hit = 1;
    }
    double wall_dist;
    if (side == 0)
        wall_dist = (side_dist_x - delta_dist_x);
    else
        wall_dist = (side_dist_y - delta_dist_y); 
	int line_height = (int)(HEIGHT / wall_dist);

    int draw_start = -line_height / 2 + HEIGHT / 2;
    if (draw_start < 0)
        draw_start = 0;

    int draw_end = line_height / 2 + HEIGHT / 2;
    if (draw_end >= HEIGHT)
        draw_end = HEIGHT - 1;
	int color;	
	if(side == 1)
	{
		puts("kk"); //side 3mrha 1 ???
		color = 0xFFFFFF;
	}
	else
		color = 0xFF0000;
    draw_vertical_line(data, x, draw_start, draw_end, color);
}

void rays_3d(t_data *data)
{
	int x = 0;
	
	while(x < WIDTH)
	{
		double camera_x = 2 * x / WIDTH - 1; // mn -1 to 1 (nss d circle)
        double ray_dir_x = data->player.dir_x + data->player.plane_x * camera_x;
        double ray_dir_y = data->player.dir_y + data->player.plane_y * camera_x;//check l plane 
		dda(data, x, ray_dir_x, ray_dir_y);
		x++;
	}
}
//draw_vertical_line(data, x, 200, 500, 0xFF0000);
//render frame / cast rays