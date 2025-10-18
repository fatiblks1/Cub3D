/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:39:46 by nrais             #+#    #+#             */
/*   Updated: 2025/10/18 18:17:05 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cube.h>

static void	ft_error(void *value)
{
	if (!value)
		exit(1);
}

void init_window(t_data *data)
{
    static char *map[] = {
        "111111",
        "100001",
        "100001",
        "100001",
        "111111",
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
void init_player(t_player *player)
{
    player->x = 4.5;  // middle of map cell
    player->y = 4.5;
    player->dir_x = 0;
    player->dir_y = -1;  // facing up
    player->plane_x = 0.66; // 66° FOV
    player->plane_y = 0;
}

void pixel_put(t_data *data, int x, int y, int color)
{
    char *dst;
    
    if(x < 0 || x >= WIDTH ||y < 0 || y >= HEIGHT)
        return ;
    dst = data->addr + (y * data->line_size + x *(data->bpp /8));
    *(unsigned int *)dst = color;
}
void minimap(t_data *data)
{
    int x;
    int y;
    int i;
    int j;
    int color ;

    y = 0;
    while(data->map[y])
    {
        x = 0;
        while(data->map[y][x])
        {
            if (data->map[y][x] == '1')
                color = 0x808080;
            else
                color = 0xFFFFFF;
            i = 0;
            while( i < 10 )
            {
                j = 0;
                while( j < 10 )
                {
                    pixel_put(data, x * 10 + j, y * 10 + i, color);
                    j++;
                }
                i++;
            }
            x++;
        }
        y++;
    }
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

void	draw_vertical_line(t_data *data, int x, int start, int end, int color)
{
	int y;

	if (start < 0) start = 0;
	if (end >= HEIGHT) end = HEIGHT - 1;

	y = start;
	while (y <= end)
	{
		pixel_put(data, x, y, color);
		y++;
	}
}

void	render_frame(t_data *data)
{
	int x = 450;
    //draw background
	background(data);
    minimap(data);
    //raycast , calculate dik distance , n3tiha l draw a vertical line
    // draw_vertical_line(data, x, 200, 500, 0xFF0000);
	mlx_put_image_to_window(data->mlx, data->window, data->img, 0, 0);
}


void display(t_player *player, t_data *data)
{
        //init data needed for the game
    init_window(data);
    init_player(player);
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
