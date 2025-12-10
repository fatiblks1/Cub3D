
#include "../cub3d.h"

void	bresenham_algo(t_data *data, int x0, int y0, int x1, int y1, int color)
{
	int	dx;
	int	dy;
	int	sx;
	int	sy;
	int	err;
	int	e2;

	dx = abs(x1 - x0);
	dy = abs(y1 - y0);
	if (x0 < x1)
		sx = 1;
	else
		sx = -1;
	if (y0 < y1)
		sy = 1;
	else
		sy = -1;
	err = dx - dy;
	while (1)
	{
		if (x0 >= 0 && x0 < WIDTH && y0 >= 0 && y0 < HEIGHT)
			pixel_put(data, x0, y0, color);
		if (x0 == x1 && y0 == y1)
			break ;
		e2 = 2 * err;
		if (e2 > -dy)
		{
			err -= dy;
			x0 += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			y0 += sy;
		}
	}
}
 
void	draw_player(t_data *data, int xc, int yc, int r, int color)
{
	int	y;
	int	x;

	y = -r;
	while (y <= r)
	{
		x = -r;
		while (x <= r)
		{
			if (x * x + y * y <= r * r)
				pixel_put(data, xc + x, yc + y, color);
			x++;
		}
		y++;
	}
}

// t_point	single_ray(t_data *data, double ray_angle)
// {
// 	double	ray_x;
// 	double	ray_y;
// 	double	step;
// 	t_point	hit;
// 	int		px;
// 	int		py;
// 	int		dx;
// 	int		dy;

// 	ray_x = data->player.x;
// 	ray_y = data->player.y;
// 	step = 0.05;
// 	while (data->map[(int)ray_y][(int)ray_x] != '1')
// 	{
// 		ray_x += cos(ray_angle) * step;
// 		ray_y += sin(ray_angle) * step;
// 	}
// 	px = data->player.x * CELL;
// 	py = data->player.y * CELL;
// 	dx = ray_x * CELL;
// 	dy = ray_y * CELL;
// 	hit.x = ray_x * CELL;  // Return in pixel coordinates
// 	hit.y = ray_y * CELL;
// 	bresenham_algo(data, px, py, dx, dy, 0x00008B);
// 	return (hit);
// }

//



t_point single_ray(t_data *data, double angle)
{
    double rayDirX = cos(angle);
    double rayDirY = sin(angle);

    int mapX = (int)data->player.x;
    int mapY = (int)data->player.y;

    double deltaDistX = fabs(1 / rayDirX);
    double deltaDistY = fabs(1 / rayDirY);

    double sideDistX;
    double sideDistY;

    int stepX;
    int stepY;
    int hit = 0;
    int side;

    if (rayDirX < 0)
    {
        stepX = -1;
        sideDistX = (data->player.x - mapX) * deltaDistX;
    }
    else
    {
        stepX = 1;
        sideDistX = (mapX + 1.0 - data->player.x) * deltaDistX;
    }

    if (rayDirY < 0)
    {
        stepY = -1;
        sideDistY = (data->player.y - mapY) * deltaDistY;
    }
    else
    {
        stepY = 1;
        sideDistY = (mapY + 1.0 - data->player.y) * deltaDistY;
    }

    // DDA loop
    while (!hit)
    {
        if (sideDistX < sideDistY)
        {
            sideDistX += deltaDistX;
            mapX += stepX;
            side = 0;
        }
        else
        {
            sideDistY += deltaDistY;
            mapY += stepY;
            side = 1;
        }

        if (data->map[mapY][mapX] == '1')
            hit = 1;
    }

    t_point result;
    if (side == 0)
        result.x = (data->player.x + (sideDistX - deltaDistX) * rayDirX) * CELL;
    else
        result.x = (data->player.x + (sideDistY - deltaDistY) * rayDirX) * CELL;

    if (side == 0)
        result.y = (data->player.y + (sideDistX - deltaDistX) * rayDirY) * CELL;
    else
        result.y = (data->player.y + (sideDistY - deltaDistY) * rayDirY) * CELL;

    return result;
}



//


void    cast_all_rays(t_data *data)
{
    double    start;
    double    step;
    double    ray_angle;
    t_point    hit;
    int        i;
    double    wx;
    double    wy;

    start = data->player.rotationAngle - (FOV / 2);
    step = FOV / WIDTH;
    i = 0;

    while (i < WIDTH)
    {
        ray_angle = start + i * step;
        hit = single_ray(data, ray_angle);

        data->rays[i].angle = ray_angle;
        data->rays[i].hitX = hit.x;
        data->rays[i].hitY = hit.y;

        // FIRST: determine orientation
        data->rays[i].side = wall_orientation(data, i);

        // Compute wall_x
        wx = fmod(hit.x, CELL);
        wy = fmod(hit.y, CELL);

        if (data->rays[i].side == 'N' || data->rays[i].side == 'S')
            data->rays[i].wall_x = wx / CELL;
        else
            data->rays[i].wall_x = wy / CELL;

        // Distance
        data->rays[i].distance = sqrt(
            pow(hit.x - data->player.x * CELL, 2) +
            pow(hit.y - data->player.y * CELL, 2)
        );

        i++;
    }
}

void	display_map(t_data *data) 
{
	int x;
	int y;
	int i;
	int j;
	int color;

	y = 0;
	while (data->map[y])
	{
		x = 0;
		while (data->map[y][x])
		{
			if (data->map[y][x] == '1')
				color = 0x006400;
			else
				color = 0xFFFFFF;
			i = 0;
			while (i < CELL)
			{
				j = 0;
				while (j < CELL)
				{
					pixel_put(data, x * CELL + j, y * CELL + i, color);
					j++;
				}
				i++;
			}
			x++;
		}
		y++;
	}
	draw_player(data, data->player.x * CELL, data->player.y * CELL, 2,
		0xFF0000);
	cast_all_rays(data);
}
