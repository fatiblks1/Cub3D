/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 18:12:32 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/11 18:15:03 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <limits.h>




typedef struct s_gc
{
	void				*ptr;
	struct s_gc			*next;
}						t_gc;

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

typedef struct s_check
{
    int no;
    int so;
    int we; 
    int ea; 
    int f; 
    int c;
}t_check;

char *get_next_line(int fd);
char	*ft_strdup(char *s);
char	**ft_split(char *s, char c);
int ft_strlen(char *s);
void	*gar_coll(int size, char flag);

#endif