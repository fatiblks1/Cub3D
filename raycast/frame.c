/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:54:51 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 20:07:33 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	update_frame(t_data *data)
{
	double	move_step;
	double	pos_x;
	double	pos_y;

	data->player.rotation_angle += data->player.dir_y * data->player.rot_speed;
	move_step = data->player.dir_x * data->player.speed;
	pos_x = data->player.x + cos(data->player.rotation_angle) * move_step;
	pos_y = data->player.y + sin(data->player.rotation_angle) * move_step;
	if (pos_y < 0 || pos_y >= data->config.height || pos_x < 0
		|| pos_x >= data->config.width)
		return ;
	if (data->map[(int)pos_y][(int)pos_x] != '1'
		&& data->map[(int)pos_y][(int)pos_x] != ' ')
	{
		data->player.x = pos_x;
		data->player.y = pos_y;
	}
}

void	render_frame(t_data *data, t_map_config *config)
{
	background(data, config);
	render_wall(data);
	cast_all_rays(data);
	mlx_put_image_to_window(data->mlx, data->window, data->img, 0, 0);
}

int	game(t_data *data, t_map_config *config)
{
	update_frame(data);
	render_frame(data, config);
	return (0);
}
