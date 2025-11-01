/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movemets.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 02:03:07 by nrais             #+#    #+#             */
/*   Updated: 2025/11/01 00:40:03 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

int	close_window(t_data *data)
{
	mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_window(data->mlx, data->window);
	exit(1);
}
//
int	key_hook(int keycode, t_data *data)
{
	if (keycode == ESC)
		close_window(data);
    else if (keycode == FORWARD)
		close_window(data);
    else if (keycode == BACK)
		close_window(data);
    else if (keycode == LEFT)
		close_window(data);
    else if (keycode == RIGHT)
		data->player.x += 1;
    else if (keycode == RIGHT)
		close_window(data);
    else if (keycode == RIGHT)
		close_window(data);
	// mlx_clear_window(data->mlx, data->window);
	//render(*data);
        return (0);
}

// int	mouse_hook(int button, int x, int y, t_data *data)
// {
//   //bonus  
// }