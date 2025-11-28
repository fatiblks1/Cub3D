/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movemets.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 02:03:07 by nrais             #+#    #+#             */
/*   Updated: 2025/11/28 21:05:44 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	close_window(t_data *data)
{
	mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_window(data->mlx, data->window);
	//free mlx
	exit(1);
}

int key_released(int keycode, t_data *data)
{
	if (keycode == ESC)
		close_window(data);
    else if (keycode == FORWARD)
		data->player.dir_x = 0;
    else if (keycode == BACK)
		data->player.dir_x = 0;
    else if (keycode == LEFT)
		data->player.dir_y = 0;
    else if (keycode == RIGHT)
		data->player.dir_y = 0;	
	return (0);
}

int	key_hook(int keycode, t_data *data)
{
	if (keycode == ESC)
		close_window(data);
    else if (keycode == FORWARD)
		data->player.dir_x = 1;
    else if (keycode == BACK)
		data->player.dir_x = -1;
    else if (keycode == LEFT)
		data->player.dir_y = -1;
    else if (keycode == RIGHT)
		data->player.dir_y = 1;
    return (0);
}

// int	mouse_hook(int button, int x, int y, t_data *data)
// {
//   //bonus  
// }


//******************* MIGHT NEED LATER********************
// void	background(t_data *data)
// {
// 	int x, y;

// 	y = 0;
// 	while (y < HEIGHT)
// 	{
// 		x = 0;
// 		while (x < WIDTH)
// 		{
// 			if (y < HEIGHT / 2)
// 				pixel_put(data, x, y, 0x87CEEB); // sky
// 			else
// 				pixel_put(data, x, y, 0x228B22); // floor
// 			x++;
// 		}
// 		y++;
// 	}
// }

// void	draw_vertical_line(t_data *data, int x, int start, int end, int color)
// {
// 	int y;

// 	if (start < 0) start = 0;
// 	if (end >= HEIGHT) end = HEIGHT - 1;

// 	y = start;
// 	while (y <= end)
// 	{
// 		pixel_put(data, x, y, color);
// 		y++;
// 	}
// }
//**********************************************************