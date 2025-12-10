/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:54:23 by nrais             #+#    #+#             */
/*   Updated: 2025/12/10 03:44:05 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

double	normalize_angle(double angle)
{
	while (angle < 0)
		angle += 2 * M_PI;
	while (angle >= 2 * M_PI)
		angle -= 2 * M_PI;
	return (angle);
}

double	correct_distortion(t_data *data, int i)
{
	// FIXED: Remove the arbitrary * 5
	return data->rays[i].distance * cos(data->rays[i].angle
			- data->player.rotationAngle);
}

double	find_wall_height(t_data *data, int i)
{
	double	height;
	double	dist_proj_plane;

	dist_proj_plane = (WIDTH / 2) / tan(FOV / 2);
	// Distance is in pixels, CELL is wall height in pixels
	height = (CELL * dist_proj_plane) / correct_distortion(data, i);
	return (height);
}

bool	is_vertical_hit(double x)
{
	double mod = fmod(x, CELL);
	return (mod < 1.0 || mod > CELL - 1.0);
}

bool	is_horizontal_hit(double y)
{
	double mod = fmod(y, CELL);
	return (mod < 1.0 || mod > CELL - 1.0);
}

char	wall_orientation(t_data *data, int i)
{
	double angle = normalize_angle(data->rays[i].angle);
	double mod_x = fmod(data->rays[i].hitX, CELL);
	double mod_y = fmod(data->rays[i].hitY, CELL);
	double tolerance = 1.0;
	
	bool is_vertical = (mod_x < tolerance || mod_x > CELL - tolerance);
	bool is_horizontal = (mod_y < tolerance || mod_y > CELL - tolerance);
	
	// Handle corner hits
	if (is_vertical && is_horizontal)
	{
		double dist_to_vert = fmin(mod_x, CELL - mod_x);
		double dist_to_horiz = fmin(mod_y, CELL - mod_y);
		
		if (dist_to_vert < dist_to_horiz)
			is_horizontal = false;
		else
			is_vertical = false;
	}
	
	// Vertical wall hit (east/west)
	if (is_vertical)
	{
		if (cos(angle) > 0)
			return 'E';
		else
			return 'W';
	}
	
	// Horizontal wall hit (north/south)
	if (is_horizontal)
	{
		if (sin(angle) > 0)
			return 'S';
		else
			return 'N';
	}
	
	// Fallback using angle only
	if (fabs(cos(angle)) > fabs(sin(angle)))
		return (cos(angle) > 0) ? 'E' : 'W';
	else
		return (sin(angle) > 0) ? 'S' : 'N';
}

// Current approach (what you should use)
void draw_vertical_line(t_data *data, int x, int start, int end, int color)
{
    int y;
    
    if (start < 0)
        start = 0;
    if (end >= HEIGHT)
        end = HEIGHT - 1;
    
    y = start;
    while (y <= end)
    {
        pixel_put(data, x, y, color);
        y++;
    }
}

int	get_rgba(int r, int g, int b)
{
	return (r << 24 | g << 16 | b << 8);
}

void	background(t_data *data, t_map_config *config)
{
	int x, y;
	
	(void)config;
	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				pixel_put(data, x, y, data->config.c);
			else
				pixel_put(data, x, y, data->config.f);
			x++;
		}
		y++;
	}
}

// void	render_wall(t_data *data)
// {
// 	int		i;
// 	int		start;
// 	int		end;
// 	double	wall;
// 	int		color;

// 	i = 0;
// 	while (i < WIDTH)
// 	{
// 		wall = find_wall_height(data, i);
// 		start = (HEIGHT / 2) - (wall / 2);
// 		end = (HEIGHT / 2) + (wall / 2);
		
// 		if (data->rays[i].side == 'N')
// 			color = 0xFF0000;  // Red
// 		else if (data->rays[i].side == 'S')
// 			color = 0x00FF00;  // Green
// 		else if (data->rays[i].side == 'E')
// 			color = 0xFF0000;  // Blue
// 		else if (data->rays[i].side == 'W')
// 			color = 0x00FF00;  // Yellow
// 		else
// 			color = 0xFFFFFF;  // White (fallback)
// 		// bresenham_algo(data, i, start, i, end, color);
// 		draw_vertical_line(data, i, start, end, color);
// 		i++;
// 	}
// }



//textures


void render_wall(t_data *data)
{
    int     x = 0;

    while (x < WIDTH)
    {
        double wall_height = find_wall_height(data, x);
        int start = (HEIGHT / 2) - (wall_height / 2);
        int end   = (HEIGHT / 2) + (wall_height / 2);

        if (start < 0) 
			start = 0;
        if (end >= HEIGHT) 
			end = HEIGHT - 1;

        // pick texture
        t_texture *tex;
        if (data->rays[x].side == 'N') tex = &data->tex_no;
        else if (data->rays[x].side == 'S') tex = &data->tex_so;
        else if (data->rays[x].side == 'E') tex = &data->tex_ea;
        else                                tex = &data->tex_we;

        // horizontal tex coordinate
        int tex_x = (int)(data->rays[x].wall_x * tex->width);
        if (tex_x < 0) tex_x = 0;
        if (tex_x >= tex->width) tex_x = tex->width - 1;

        // vertical sampling step
        double step = (double)tex->height / wall_height;
        double tex_pos = (start - (HEIGHT - wall_height) / 2) * step;

        for (int y = start; y < end; y++)
        {
            int tex_y = (int)tex_pos;
            tex_pos += step;

            unsigned int *tp = (unsigned int *)tex->addr;
            unsigned int color = tp[tex_y * tex->width + tex_x];

            pixel_put(data, x, y, color);
        }
        x++;
    }
}




//

