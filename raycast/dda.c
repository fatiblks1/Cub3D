/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:40:30 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 22:45:41 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	orientation(int side, int i, t_data *data)
{
	double	angle;

	angle = normalize_angle(data->rays[i].angle);
	if (side == 0)
	{
		if (cos(angle) > 0)
			return ('E');
		else
			return ('W');
	}
	else
	{
		if (sin(angle) > 0)
			return ('S');
		else
			return ('N');
	}
	return ('X');
}

void	dda_init(t_data *data, t_dda *var, double angle)
{
	var->dir_x = cos(angle);
	var->dir_y = sin(angle);
	var->map_x = (int)data->player.x;
	var->map_y = (int)data->player.y;
	var->delta_x = fabs(1 / var->dir_x);
	var->delta_y = fabs(1 / var->dir_y);
	var->side_dist_x = 0;
	var->side_dist_y = 0;
	var->step_x = 0;
	var->step_y = 0;
}

t_point	hit_point(t_data *data, t_dda *var, int side)
{
	t_point	hit;

	if (side == 0)
		hit.x = (data->player.x + (var->side_dist_x - var->delta_x)
				* var->dir_x);
	else
		hit.x = (data->player.x + (var->side_dist_y - var->delta_y)
				* var->dir_x);
	if (side == 0)
		hit.y = (data->player.y + (var->side_dist_x - var->delta_x)
				* var->dir_y);
	else
		hit.y = (data->player.y + (var->side_dist_y - var->delta_y)
				* var->dir_y);
	hit.side = side;
	return (hit);
}

void	init_vars(int *hit, int *side)
{
	*hit = 0;
	*side = 0;
}

int	dda_loop(t_data *data, t_dda *var)
{
	int	hit;
	int	side;

	init_vars(&hit, &side);
	check_side(data, var);
	while (!hit)
	{
		if (var->side_dist_x < var->side_dist_y)
		{
			var->side_dist_x += var->delta_x;
			var->map_x += var->step_x;
			side = 0;
		}
		else
		{
			var->side_dist_y += var->delta_y;
			var->map_y += var->step_y;
			side = 1;
		}
		if (check_bounds(data, var) == 1)
			hit = 1;
		else if (data->map[var->map_y][var->map_x] == '1')
			hit = 1;
	}
	return (side);
}
