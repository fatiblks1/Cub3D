/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:39:46 by nrais             #+#    #+#             */
/*   Updated: 2025/11/28 22:25:39 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void update_frame(t_data *data)
{
    double moveStep;
    double pos_x;
    double pos_y;

    data->player.rotationAngle += data->player.dir_y * data->player.rotSpeed;
    moveStep = data->player.dir_x * data->player.speed;
    
    pos_x = data->player.x + cos(data->player.rotationAngle) * moveStep;
    pos_y = data->player.y + sin(data->player.rotationAngle) * moveStep;
    if (pos_y < 0 || pos_y >= HEIGHT || pos_x < 0 || pos_x >= WIDTH)
        return;
    if(data->map[(int)pos_y][(int)pos_x] != '1')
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

int game(t_data *data, t_map_config *config)
{
    update_frame(data);
    render_frame(data, config);
    return(0);
}

// void raycast(t_data data)
// {
//     init_player(&data);
//     mlx_loop_hook(data.mlx, game, &data);
//     mlx_loop(data.mlx);
// }
