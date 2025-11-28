/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 18:30:33 by nrais             #+#    #+#             */
/*   Updated: 2025/11/28 19:26:56 by nrais            ###   ########.fr       */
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

#define TITLE "cub3D" 
#define WIDTH 1400
#define HEIGHT 1000
#define CELL 25

#define ESC 53
#define CLOSE_BUTTON 17
//MOVEMENTS
#define FORWARD 126
#define BACK  125
#define LEFT 123
#define RIGHT 124

#define FOV (M_PI / 6 )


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

typedef struct s_player
{
   double x;
   double y;
   double speed;
   double rotSpeed;
   double dir_x;
   double dir_y;
   double rotationAngle;    
   
} t_player;

typedef struct s_point 
{
    double x;
    double y;   
} t_point;


typedef struct s_rays
{
    double angle;
    double distance;
    double hitX;
    double hitY;
    char side;
} t_rays;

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
       t_map_config config;
       t_player player;
       t_rays rays[WIDTH];
       
} t_data;


//FUNCTIONS
int	key_hook(int keycode, t_data *data);
int key_released(int keycode, t_data *data);
int	close_window(t_data *data);
void pixel_put(t_data *data, int x, int y, int color);
void display_map(t_data *data);
void init_window(t_data *data);
void init_player(t_data *data);
void pixel_put(t_data *data, int x, int y, int color);
double normalize_angle( double angle);//might not need
char wall_orientation(t_data *data, int i);
void	background(t_data *data);
void render_wall(t_data *data);
// void rays_3d(t_data *data);
#endif