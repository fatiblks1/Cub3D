/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 06:33:19 by nrais             #+#    #+#             */
/*   Updated: 2025/11/28 23:10:24 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//wall dist
double normalize_angle(double angle )//what s the purpose ?
{
    if ( angle < 0)
        angle  = ( 2 * M_PI) + angle ;
    return ( angle );
}

double correct_distortion(t_data *data, int i)
{
    double dist;

    dist = data->rays[i].distance * 5 *  cos( data->rays[i].angle - data->player.rotationAngle);
    return( dist);
}

double find_wall_height( t_data *data, int i)
{
    double height;
    double dist_proj_plane;
    
    dist_proj_plane = ( WIDTH / 2) / tan( FOV / 2);
    height = ( CELL * dist_proj_plane) / correct_distortion(data, i);
    return (height);
}
//wall orientation 
char wall_orientation(t_data *data, int i)//stripes appear
{
    char or;
    double offset_x;
    double offset_y;
    
    or = 'X';
    offset_x = fmod(data->rays[i].hitX , CELL);
    offset_y = fmod(data->rays[i].hitY , CELL);
    if(offset_x < 10)
        or= 'W';
    if(offset_x > CELL - 10)
        or= 'E';
    if(offset_y < 10)
        or= 'N';
    if(offset_y > CELL - 10)
        or= 'S';
    return(or); 
}
//RENDER WALLS
void	draw_vertical_line(t_data *data, int x, int start, int end, int color)
{
	int y;

	if (start < 0) 
        start = 0;
	if (end >= HEIGHT) 
        end = HEIGHT - 1;
	y = start;
	while (y <= end)
	{
		pixel_put(data, x, y, color);
		y++;
	}
}
void	background(t_data *data , t_map_config *config)
{
    (void)config;
	int x, y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				pixel_put(data, x, y, 0x0000FF); // sky data->config.c // weird colors
			else
				pixel_put(data, x, y, 0xFFFFFF); // floor data->config.c
			x++;
		}
		y++;
	}
}

void render_wall(t_data *data)
{
    int i ;
    int start;
    int end;
    double wall;
    int color;

    i = 0;
    while( i < WIDTH)
    {
        wall = find_wall_height(data, i);
        start = (HEIGHT / 2) - (wall / 2);
        end = (HEIGHT /2) + (wall / 2); 
        // if (data->rays[i].side == 'N') 
        //     color = 0xFF0000;
        // else if (data->rays[i].side == 'S') 
        //     color = 0x0000FF;
        // else if (data->rays[i].side == 'E') 
        //     color = 0xFF0000;
        // else if (data->rays[i].side == 'W') 
        //     color = 0x0000FF;
        color = 0xFF0000;
        draw_vertical_line(data, i, start, end, color);
        i++;
    }
}
