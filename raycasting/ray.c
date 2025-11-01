/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 23:07:17 by nrais             #+#    #+#             */
/*   Updated: 2025/11/01 03:33:29 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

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

void dda(t_data *data, int x, int y, int x0, int y0)
{
    int a;
    int b;
    
    
}

//draw_vertical_line(data, x, 200, 500, 0xFF0000);
//render frame / cast rays