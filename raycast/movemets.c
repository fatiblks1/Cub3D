/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movemets.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:41:00 by nrais             #+#    #+#             */
/*   Updated: 2025/12/21 23:22:57 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	close_window(t_data *data)
{
	mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_window(data->mlx, data->window);
	exit(1);
}

int	key_released(int keycode, t_data *data)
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

int mouse_move(int x, int y, void *param)
{
    t_data *data;
    static int last_x;
    int delta_x;
    (void)y;
	
    data = (t_data *)param;
    delta_x = x - last_x;
    last_x = x;
    data->player.rotation_angle += delta_x * M_SENSE;//sens
    return (0);
}

