/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:54:23 by nrais             #+#    #+#             */
/*   Updated: 2025/12/17 18:54:19 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"


double	correct_distortion(t_data *data, int i)
{
	return data->rays[i].distance * cos(data->rays[i].angle
			- data->player.rotationAngle);//projects the ray perpendicularely to avoid dik l fish eye
}

double	find_wall_height(t_data *data, int i)
{
	double	height;
	double	dist_proj_plane;

	dist_proj_plane = (WIDTH / 2) / tan(FOV / 2);
	height = (CELL * dist_proj_plane) / correct_distortion(data, i);//fov kbir atban fih l fish eye effects
	return (height);
}//converts hight into pixels 

//textures

void render_wall(t_data *data)
{
    int  x;
    int y;
    int start;
    int end ;
    t_texture *tex;
    double wall_height;

    x = 0;
    while (x < WIDTH)
    {
        wall_height = find_wall_height(data, x);
        start = (HEIGHT / 2) - (wall_height / 2);
        end   = (HEIGHT / 2) + (wall_height / 2);
        if (start < 0) 
			start = 0;
        if (end >= HEIGHT) 
			end = HEIGHT - 1;
        // pick texture
        if (data->rays[x].side == 'N')
			tex = &data->tex_no;
        else if (data->rays[x].side == 'S') 
            tex = &data->tex_so;
        else if (data->rays[x].side == 'E') 
            tex = &data->tex_ea;
        else                                
            tex = &data->tex_we;
        // horizontal tex coordinate
        int tex_x = (int)(data->rays[x].wall_x * tex->width);
        if (tex_x < 0) 
            tex_x = 0;
        if (tex_x >= tex->width) 
            tex_x = tex->width - 1;
        // vertical sampling step
        double step = (double)tex->height / wall_height;
        double tex_pos = (start - (HEIGHT - wall_height) / 2) * step;
        y = start;
        while (y < end)
		{
			int tex_y;

			tex_y = (int)tex_pos;
			tex_pos += step;
			if (tex_y < 0)
				tex_y = 0;
			if (tex_y >= tex->height)
				tex_y = tex->height - 1;
			unsigned int *tp = (unsigned int *)tex->addr;
			unsigned int color = tp[tex_y * tex->width + tex_x];
			pixel_put(data, x, y, color);
			y++;
		}
			x++;
	}
}


//norm


// t_texture	*get_wall_texture(t_data *data, int x, int *tex_x)
// {
// 	t_texture	*tex;

// 	if (data->rays[x].side == 'N')
// 		tex = &data->tex_no;
// 	else if (data->rays[x].side == 'S')
// 		tex = &data->tex_so;
// 	else if (data->rays[x].side == 'E')
// 		tex = &data->tex_ea;
// 	else
// 		tex = &data->tex_we;
// 	*tex_x = (int)(data->rays[x].wall_x * tex->width);
// 	if (*tex_x < 0)
// 		*tex_x = 0;
// 	if (*tex_x >= tex->width)
// 		*tex_x = tex->width - 1;
// 	return (tex);
// }


// void	draw_wall_column(t_data *data, int x,
//     t_texture *tex, int tex_x)
// {
// int		y;
// double	step;
// double	tex_pos;
// int		tex_y;
// unsigned int	*tp;

// step = (double)tex->height / data->wall_height;
// tex_pos = (data->start - (HEIGHT - data->wall_height) / 2) * step;
// y = data->start;
// tp = (unsigned int *)tex->addr;
// while (y < data->end)
// {
// tex_y = (int)tex_pos;
// tex_pos += step;
// if (tex_y < 0)
//     tex_y = 0;
// if (tex_y >= tex->height)
//     tex_y = tex->height - 1;
// pixel_put(data, x, y,
//     tp[tex_y * tex->width + tex_x]);
// y++;
// }
// }


// void	render_wall(t_data *data)
// {
// 	int			x;
// 	int			tex_x;
// 	t_texture	*tex;

// 	x = 0;
// 	while (x < WIDTH)
// 	{
// 		data->wall_height = find_wall_height(data, x);
// 		data->start = (HEIGHT / 2) - (data->wall_height / 2);
// 		data->end = (HEIGHT / 2) + (data->wall_height / 2);
// 		if (data->start < 0)
// 			data->start = 0;
// 		if (data->end >= HEIGHT)
// 			data->end = HEIGHT - 1;
// 		tex = get_wall_texture(data, x, &tex_x);
// 		draw_wall_column(data, x, tex, tex_x);
// 		x++;
// 	}
// }
