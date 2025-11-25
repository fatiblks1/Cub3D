/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 06:33:19 by nrais             #+#    #+#             */
/*   Updated: 2025/11/25 20:41:33 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

//horinetal => xstep = ystep /tan(angle) , ystep = cell;
//vertical => xstep = cell , y_step = xstep * tan(angle0); map ndex
void horizental_dis(t_data *data)
{
    
}

void vertical_dis()
{
    
}
double normalize_angle(double angle )
{
    if ( angle < 0)
        angle  = ( 2 * M_PI) + angle ;
    return ( angle );
}