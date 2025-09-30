/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:08:37 by fbelkass          #+#    #+#             */
/*   Updated: 2025/09/30 15:48:46 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int ft_strlen(char *s)
{
    int i;

    i = 0;
    while(s[i])
        i++;
    return(i);
}

int ft_strcmp(char *s1,char *s2)
{
    int i;

    i = 0;
    while (s1[i] || s2[i])
    {
        if(s1[i] == s2[i])
            i++;
        else
            return(1);
    }
    return(0);
}

int print_str(char *s)
{
    int i;

    i = 0;
    while(s[i])
    {
        write(1,&s[i],1);
        i++;
    }
}

int count_dots(char *filename)
{
    int c;
    int i;

    i = 0;
    c = 0;
    while (filename[i])
    {
        if(filename[i] == '.')
            c++;
        i++;
    }
    if(c != 1)
        return(0);
    return(1);
}

int open_file(char *filename)
{
    int fd;
    char *line;
    
    fd = open(filename,O_RDONLY);
    if(fd < 0)
        return(0);
    line = get_next_line(fd);
    if(!line)
        return(0);
    free(line);
    return(1);
}


int check_file(char *filename)
{
    int c;
    char *s;
    int i;

    s = malloc(5);
    if(!s)
        return(0);
    c = ft_strlen(filename) - 4;
    i = 0;
    while(i < 4)
    {
        s[i] = filename[c + i];
        i++;
    }
    s[i] = '\0';
    if(ft_strcmp(s,".cub"))
    {
        free(s);
        return(0);
    }
    free(s);
    if(!count_dots(filename))
        return(0);
    if(!open_file(filename))
        return(0);
    return(1);
}

int main(int argc,char **argv)
{
    if(argc != 2)
    {
        print_str("Usage: ./cub3d <map.cub>\n");
        return(0);
    }
    if(!check_file(argv[1]))
        return(0);
}
