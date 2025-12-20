/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 01:38:08 by nrais             #+#    #+#             */
/*   Updated: 2025/12/20 01:42:38 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
//max width o height 200
void minimap(t_data *data)
{
    
    draw_player(data, data->player.x * CELL, data->player.y * CELL, 2,
		0xFF0000);
}