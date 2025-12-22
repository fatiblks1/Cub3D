/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 17:40:30 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 20:15:21 by fbelkass         ###   ########.fr       */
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

void	display(t_data *data)
{
	cast_all_rays(data);
}
