/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:08:37 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/01 18:25:30 by fbelkass         ###   ########.fr       */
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

// int open_file(char *filename)
// {
//     int fd;
//     char *line;
    
//     fd = open(filename,O_RDONLY);
//     if(fd < 0)
//         return(0);
//     line = get_next_line(fd);
//     if(!line)
//     {
//         close(fd);
//         return(0);
//     }
//     free(line);
//     close(fd);
//     return(1);
// }

// FIXED open_file (Avoids GNL side effects)
int open_file(char *filename)
{
    int fd;
    char buffer[1];
    
    fd = open(filename,O_RDONLY);
    if(fd < 0)
    {
        print_str("Error\nCould not open file.\n");
        return(0);
    }
    
    // Check if the file is readable/not empty using read, not GNL
    if (read(fd, buffer, 1) <= 0)
    {
        close(fd);
        return(0); // File is empty or not readable
    }
    
    close(fd);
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

char *get_word(char *s)
{
    int i;
    char *r;

    i = 0;
    while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\n')
        i++;
    r = malloc(i + 1);
    if(!r)
        return(NULL);
    i = 0;
    while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\n')
    {
        r[i] = s[i];
        i++;
    }
    r[i] = '\0';
    return(r);
}

char *get_path(char *line)
{
    int i;

    i = 0;
    while(line[i] && line[i] != ' ' && line[i] != '\t')
        i++;
    while(line[i] && line[i] == ' ' && line[i] == '\t')
        i++;
    if(line[i])
        return(line + i);
    else
        return(NULL);
}

int check_path(char *path)
{
    int fd;
    
    fd = open(path,O_RDONLY);
    if(fd < 0)
        return(0);
    close(fd);
    return(1);
}

int check_3_numbers(char *line)
{
    
}

int check_repeat(int fd)
{
    char *line;
    char *r;
    t_check check;
    
    check.we = 0;
    check.so = 0;
    check.no = 0;
    check.ea = 0;
    check.f = 0;
    check.c = 0;
    
    line = get_next_line(fd);
    if(!line)
        return(0);
    while (line)
    {
        r = get_word(line);
        free(line);
        if(!r)
            return(0);
        if(!ft_strcmp(r,"NO"))
        {
            if(check.no == 1)
            {
                free(r);
                return(0);
            }
            check.no = 1;
        }
        else if(!ft_strcmp(r,"SO"))
        {
            if(check.so == 1)
            {
                free(r);
                return(0);
            }
            check.so = 1;
        }
        else if (!ft_strcmp(r,"WE"))
        {
            if(check.we == 1)
            {
                free(r);
                return(0);
            }
            check.we = 1;
        }
        else if (!ft_strcmp(r,"EA"))
        {
            if(check.ea == 1)
            {
                free(r);
                return(0);
            }
            check.ea = 1;
        }
        else if (!ft_strcmp(r,"F"))
        {
            if(check.f == 1)
            {
                free(r);
                return(0);
            }
            check.f = 1;
        }
        else if (!ft_strcmp(r,"C"))
        {
            if(check.c == 1)
            {
                free(r);
                return(0);
            }
            check.c = 1;
        }
        line = get_next_line(fd);
    }
    if(!check.no || !check.so || !check.we || !check.ea || !check.f || !check.c)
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
    int fd = open(argv[1],O_RDONLY);
    if(!check_repeat(fd))
    {
        write(1,"0\n",2);
    }
    else
        write(1,"1\n",2);
    close(fd);
}
