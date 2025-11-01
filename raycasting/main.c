/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:39:46 by nrais             #+#    #+#             */
/*   Updated: 2025/11/01 03:25:29 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

static void	ft_error(void *value)
{
	if (!value)
		exit(1);
}

void init_window(t_data *data)
{
    static char *map[] = {
        "11111111",
        "10010001",
        "10001001",
        "10000101",
        "11111111",
        NULL
    };
    data->mlx = mlx_init();
    ft_error(data->mlx);
    data->window= mlx_new_window(data->mlx, WIDTH, HEIGHT, TITLE);
    ft_error(data->window);
    data->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
    ft_error(data->img);
    data->addr = mlx_get_data_addr(data->img, &data->bpp, &data->line_size, &data->endian);
    ft_error(data->addr);
    data->map = map;
    mlx_key_hook(data->window, key_hook, data);
    mlx_hook(data->window, CLOSE_BUTTON, 0, close_window, data);
    //keyhooks & mouehooks
}
void init_player(t_data *data, t_player *player)
{
    data->player.x = 3;  // middle of map cell scale hwa 10 pixels per cell
    data->player.y = 3;
    data->player.dir_x = 0;
    data->player.dir_y = 0;  // east or roght
    data->player.plane_x = 0.66; // 66° FOV
    data->player.plane_y = 0;
}

void pixel_put(t_data *data, int x, int y, int color)
{
    char *dst;
    
    if(x < 0 || x >= WIDTH ||y < 0 || y >= HEIGHT)
        return ;
    dst = data->addr + (y * data->line_size + x *(data->bpp /8));
    *(unsigned int *)dst = color;
}

void	background(t_data *data)
{
	int x, y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				pixel_put(data, x, y, 0x87CEEB); // sky
			else
				pixel_put(data, x, y, 0x228B22); // floor
			x++;
		}
		y++;
	}
}


void	render_frame(t_data *data)
{
	background(data);
    minimap(data);
    //raycast , calculate dik distance , n3tiha l draw a vertical line
	mlx_put_image_to_window(data->mlx, data->window, data->img, 0, 0);
}


void display(t_player *player, t_data *data)
{
      //init data needed for the game
    init_window(data);
    init_player(data, player);
    //init_map();
    
        //draw frames (background , rays etc)
    render_frame(data);
    mlx_loop(data->mlx);
}
int main(int ac, char **av)
{
    (void)ac;
    (void)av;
    t_player player;
    t_data data;
    // parcing();
    display(&player, &data);
    return 0;
    
}
