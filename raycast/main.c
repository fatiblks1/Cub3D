/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:54:51 by nrais             #+#    #+#             */
/*   Updated: 2025/12/09 09:56:58 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	update_frame(t_data *data)
{
	double	move_step;
	double	pos_x;
	double	pos_y;

	data->player.rotationAngle += data->player.dir_y * data->player.rotSpeed;
	move_step = data->player.dir_x * data->player.speed;
	pos_x = data->player.x + cos(data->player.rotationAngle) * move_step;
	pos_y = data->player.y + sin(data->player.rotationAngle) * move_step;
	
	// FIXED: Check bounds correctly (player position is in grid coordinates)
	// Get map dimensions
	int map_height = 0;
	while (data->map[map_height])
		map_height++;
	int map_width = 0;
	if (map_height > 0)
		while (data->map[0][map_width])
			map_width++;
	
	if (pos_y < 0 || pos_y >= map_height || pos_x < 0 || pos_x >= map_width)
		return ;
	if (data->map[(int)pos_y][(int)pos_x] != '1')
	{
		data->player.x = pos_x;
		data->player.y = pos_y;
	}
}

void	render_frame(t_data *data, t_map_config *config)
{
	background(data, config);
	render_wall(data);
	display_map(data);
	mlx_put_image_to_window(data->mlx, data->window, data->img, 0, 0);
}

int	game(t_data *data, t_map_config *config)
{
	update_frame(data);
	render_frame(data, config);  // Pass NULL if you don't need config in render
	return (0);
}

// void raycast(t_data data)
// {
//     init_player(&data);
//     mlx_loop_hook(data.mlx, game, &data);
//     mlx_loop(data.mlx);
// }
