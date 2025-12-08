/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 06:13:07 by nrais             #+#    #+#             */
/*   Updated: 2025/11/30 00:22:23 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void	ft_error(void *value)
{
	if (!value)
		exit(1);
}

void	init_window(t_data *data, t_map_config *mapy)
{
	data->mlx = mlx_init();
	ft_error(data->mlx);
	data->window = mlx_new_window(data->mlx, WIDTH, HEIGHT, TITLE);
	ft_error(data->window);
	data->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	ft_error(data->img);
	data->addr = mlx_get_data_addr(data->img, &data->bpp, &data->line_size,
			&data->endian);
	ft_error(data->addr);
	data->map = mapy->map;
	mlx_hook(data->window, 2, 1L << 0, key_hook, data); // KeyPress
	mlx_hook(data->window, 3, 1L << 1, key_released, data);
	mlx_hook(data->window, CLOSE_BUTTON, 0, close_window, data);
}

void	init_player(t_data *data, t_map_config *config)
{
	data->player.x = config->x;
	data->player.y = config->y;
	data->player.dir_x = 0;                      // walk
	data->player.dir_y = 0;                      // turn
	data->player.rotationAngle = (3 * M_PI) / 2;// data->config.direction should be converted
	data->player.speed = 0.05;
	data->player.rotSpeed = (M_PI / 180);
}

void	pixel_put(t_data *data, int x, int y, int color)
{
	char	*dst;

	// if(x < 0 || x >= WIDTH ||y < 0 || y >= HEIGHT)
	//     return ;
	dst = data->addr + (y * data->line_size + x * (data->bpp / 8));
	*(unsigned int *)dst = color;
}
