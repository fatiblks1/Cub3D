/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:39:46 by nrais             #+#    #+#             */
/*   Updated: 2025/10/12 21:18:53 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cub3d.h>

static void	ft_error(void *value)
{
	if (!value)
		exit(1);
}

void init_window(t_data *data)
{
    data->mlx = mlx_init();
    ft_error(data->mlx);
    data->window= mlx_new_window(data->mlx, WIDTH, HEIGHT, TITLE);
    ft_error(data->window);
    data->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
    ft_error(data->img);
    data->addr = mlx_get_data_addr(data->img, &data->bpp, &data->line_size, &data->endian);
    ft_error(data->addr);
    //keyhooks & mouehooks
}
void init_player(t_map_config *pos)
{
    pos->x = 400;
    pos->y = 300;
    pos->direction = 'N';
    
    
}
void render(t_data *data, int x, int y, int color)
{
    char *dst;
    
    if(x < 0 || x >= WIDTH ||y < 0 || y >= HEIGHT)
        return ;
    dst = data->addr + (y * data->line_size + x *(data->bpp /8));
    *(unsigned int *)dst = color;

}
void display(t_map_config *map, t_data *data)
{
    init_window(data);
    init_player(map);
    
//    render(data, map->x, map->y, 0xFF0000);
//    mlx_put_image_to_window(data->mlx, data->window, data->img, map->x, map->y);
    mlx_loop(data->mlx);
}
int main(int ac, char **av)
{
    (void)ac;
    (void)av;
    t_map_config map;
    t_data data;
    // parcing();
    display(&map, &data);
    return 0;
    
}