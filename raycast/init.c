/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:40:23 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 23:00:54 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	ft_error(void *value)
{
	if (!value)
		return (1);
	return (0);
}

int	init_window(t_data *data, t_map_config *mapy)
{
	data->fov = M_PI / 8;
	data->mlx = mlx_init();
	ft_error(data->mlx);
	data->config = *mapy;
	load_textures(data);
	data->window = mlx_new_window(data->mlx, WIDTH, HEIGHT, TITLE);
	ft_error(data->window);
	data->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	ft_error(data->img);
	data->addr = mlx_get_data_addr(data->img, &data->bpp, &data->line_size,
			&data->endian);
	ft_error(data->addr);
	data->map = mapy->map;
	mlx_hook(data->window, 2, 1L << 0, key_hook, data);
	mlx_hook(data->window, 3, 1L << 1, key_released, data);
	mlx_hook(data->window, CLOSE_BUTTON, 0, close_window, data);
	mlx_hook(data->window, 6, 1L << 6, mouse_move, data);
	return (0);
}

double	player_direction(t_data *data)
{
	char	dir;
	double	angle;

	angle = 0;
	dir = data->config.direction;
	if (dir == 'S')
		angle = M_PI / 2;
	else if (dir == 'N')
		angle = (3 * M_PI) / 2;
	else if (dir == 'E')
		angle = 0;
	else if (dir == 'W')
		angle = M_PI;
	return (angle);
}

void	init_player(t_data *data, t_map_config *config)
{
	data->player.x = config->x + 0.5;
	data->player.y = config->y + 0.5;
	data->player.dir_x = 0;
	data->player.dir_y = 0;
	data->player.rotation_angle = player_direction(data);
	data->player.speed = 0.10;
	data->player.rot_speed = (M_PI / 180);
}

void	pixel_put(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = data->addr + (y * data->line_size + x * (data->bpp / 8));
	*(unsigned int *)dst = color;
}
