/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 03:45:54 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 23:01:18 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

t_point	single_ray(t_data *data, double angle)
{
	t_dda	var;
	int		side;

	dda_init(data, &var, angle);
	side = dda_loop(data, &var);
	return (hit_point(data, &var, side));
}

void	cast_all_rays(t_data *data)
{
	double	start;
	double	ray_angle;
	t_point	hit;
	int		i;

	start = data->player.rotation_angle - (data->fov / 2);
	i = 0;
	while (i < WIDTH)
	{
		ray_angle = start + i * (data->fov / WIDTH);
		hit = single_ray(data, ray_angle);
		data->rays[i].angle = ray_angle;
		data->rays[i].hitx = hit.x;
		data->rays[i].hity = hit.y;
		data->rays[i].side = orientation(hit.side, i, data);
		data->rays[i].distance = get_distance(hit.x - data->player.x, hit.y
				- data->player.y);
		if (data->rays[i].side == 'N' || data->rays[i].side == 'S')
			data->rays[i].wall_x = hit.x - floor(hit.x);
		else
			data->rays[i].wall_x = hit.y - floor(hit.y);
		i++;
	}
}
