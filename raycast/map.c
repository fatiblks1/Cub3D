/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:40:30 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 03:05:24 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:42:18 by nrais             #+#    #+#             */
/*   Updated: 2025/12/13 03:45:16 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

// void	draw_player(t_data *data, int xc, int yc, int r, int color)
// {
// 	int	y;
// 	int	x;

// 	y = -r;
// 	while (y <= r)
// 	{
// 		x = -r;
// 		while (x <= r)
// 		{
// 			if (x * x + y * y <= r * r)
// 				pixel_put(data, xc + x, yc + y, color);
// 			x++;
// 		}
// 		y++;
// 	}
// }

// void	bresenham_algo(t_data *data, int x0, int y0, int x1, int y1, int color)
// {
// 	int	dx;
// 	int	dy;
// 	int	sx;
// 	int	sy;
// 	int	err;
// 	int	e2;

// 	dx = abs(x1 - x0);
// 	dy = abs(y1 - y0);
// 	if (x0 < x1)
// 		sx = 1;
// 	else
// 		sx = -1;
// 	if (y0 < y1)
// 		sy = 1;
// 	else
// 		sy = -1;
// 	err = dx - dy;
// 	while (1)
// 	{
// 		if (x0 >= 0 && x0 < WIDTH && y0 >= 0 && y0 < HEIGHT)
// 			pixel_put(data, x0, y0, color);
// 		if (x0 == x1 && y0 == y1)
// 			break ;
// 		e2 = 2 * err;
// 		if (e2 > -dy)
// 		{
// 			err -= dy;
// 			x0 += sx;
// 		}
// 		if (e2 < dx)
// 		{
// 			err += dx;
// 			y0 += sy;
// 		}
// 	}
// }


char	orientation(int side, int i, t_data *data)
{
	double	angle;

	angle = normalize_angle(data->rays[i].angle);
	if (side == 0)
	{
		if (cos(angle) > 0)
			return ('E');
		else
			return ('W');
	}
	else
	{
		if (sin(angle) > 0)
			return ('S');
		else
			return ('N');
	}
	return ('X');
}

// minimap
void	display(t_data *data)
{
	// int	x;
	// int	y;
	// int	i;
	// int	j;
	// int	color;

	// y = 0;
	// while (data->map[y])
	// {
	// 	x = 0;
	// 	while (data->map[y][x])
	// 	{
	// 		if (data->map[y][x] == '1')
	// 			color = 0x006400;
	// 		else
	// 			color = 0xFFFFFF;
	// 		i = 0;
	// 		while (i < CELL)
	// 		{
	// 			j = 0;
	// 			while (j < CELL)
	// 			{
	// 				pixel_put(data, x * CELL + j, y * CELL + i, color);
	// 				j++;
	// 			}
	// 			i++;
	// 		}
	// 		x++;
	// 	}
	// 	y++;
	// }
	// draw_player(data, data->player.x * CELL, data->player.y * CELL, 2,
	// 	0xFF0000);
	cast_all_rays(data);
}
