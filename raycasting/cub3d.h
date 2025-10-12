/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:30:33 by nrais             #+#    #+#             */
/*   Updated: 2025/10/10 23:37:15 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include <math.h>
#include <mlx.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/time.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600
#define TITLE "cub3D" 

//struct//
typedef struct s_map_config
{
    char *no;
    char *so;
    char *we;
    char *ea;
    
    int f;
    int c;
    char **map;
    int width;
    int height;
    int x;
    int y;
    char direction;
}t_map_config;

 //Descriptions 
        // Path to the North wall texture (string)
        // Path to the South wall texture
        // Path to the West wall texture
        // Path to the East wall texture

        // Encoded RGB value for the floor color
        // Encoded RGB value for the ceiling color

        // 2D array representing the map
        // Maximum width of the map
        // Number of rows (height of the map)

        // Player’s X position inside the map
        // Player’s Y position inside the map
        // Player’s initial direction ('N', 'S', 'E', 'W')

typedef struct s_data
{
       void *window;
       void *mlx;
       void *img;
       void *addr;
       int bpp;
       int line_size;
       int endian;
       
} t_data;

#endif