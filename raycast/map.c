
#include "../cub3d.h"
 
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


char orientation(int side, int i, t_data *data)
{
	double angle;

	angle = normalize_angle(data->rays[i].angle);
	if (side == 0) //vertical
	{
		if (cos(angle) > 0)
			return 'E';
		else
			return 'W';
	}
	else //horz
	{
		if (sin(angle) > 0)
			return 'S';
		else
			return 'N';
	}
	return ('X');
}

//minimap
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
					// pixel_put(data, x * CELL + j, y * CELL + i, color); 
					j++;
				}
				i++;
			}
			x++;
		}
		y++;
	}
	// draw_player(data, data->player.x * CELL, data->player.y * CELL, 2,
		// 0xFF0000);
	cast_all_rays(data);
}
