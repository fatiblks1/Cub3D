/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:30:33 by nrais             #+#    #+#             */
/*   Updated: 2025/11/02 00:27:31 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
#define CUBE_H

#include <math.h>
#include <mlx.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 600
#define TITLE "cub3D" 

#define ESC 53
#define CLOSE_BUTTON 17
//MOVEMENTS
#define FORWARD 13
#define BACK  1
#define LEFT 0
#define RIGHT 2
//FOV
#define LOOK_LEFT 37
#define LOOK_RIGHT 39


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

//players data
typedef struct s_player
{
   double x;
   double y;
   double plane_x;
   double plane_y;
   double dir_x;
   double dir_y;    
   
} t_player;

//mlx data 
typedef struct s_data
{
       void *window;
       void *mlx;
       void *img;
       void *addr;
       int bpp;
       int line_size;
       int endian;
       char **map;
       t_player player;
       
} t_data;

//hadi dyal raycast
// typedef struct s_ray
// {
// 	double	camera_x;
// 	double	ray_dir_x;
// 	double	ray_dir_y;
// 	int		map_x;
// 	int		map_y;
// 	double	side_dist_x;
// 	double	side_dist_y;
// 	double	delta_dist_x;
// 	double	delta_dist_y;
// 	double	perp_wall_dist;
// 	int		step_x;
// 	int		step_y;
// 	int		hit;
// 	int		side;
// }	t_ray;

//FUNCTIONS
int	key_hook(int keycode, t_data *data);
int	close_window(t_data *data);
void pixel_put(t_data *data, int x, int y, int color);
void minimap(t_data *data);
void rays_3d(t_data *data);
#endif