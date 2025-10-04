/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:08:37 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/04 17:02:34 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int ft_strlen(char *s)
{
    int i = 0;
    while (s[i])
        i++;
    return i;
}

int ft_strcmp(char *s1, char *s2)
{
    int i = 0;
    while (s1[i] || s2[i])
    {
        if (s1[i] != s2[i])
            return 1;
        i++;
    }
    return 0;
}

void print_str(char *s)
{
    int i = 0;
    while (s[i])
    {
        write(1, &s[i], 1);
        i++;
    }
}

int count_dots(char *filename)
{
    int i = 0;
    int c = 0;
    while (filename[i])
    {
        if (filename[i] == '.')
            c++;
        i++;
    }
    return (c == 1);
}

int open_file(char *filename)
{
    int fd;
    char buffer[1];

    fd = open(filename, O_RDONLY);
    if (fd < 0)
    {
        print_str("Error\nCould not open file.\n");
        return 0;
    }
    if (read(fd, buffer, 1) <= 0)
    {
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

int check_file(char *filename)
{
    int len;
    char *s;
    int i;

    if (ft_strlen(filename) < 4)
        return 0;
    s = malloc(5);
    if (!s)
        return 0;
    len = ft_strlen(filename) - 4;
    for (i = 0; i < 4; i++)
        s[i] = filename[len + i];
    s[i] = '\0';
    if (ft_strcmp(s, ".cub"))
    {
        free(s);
        return 0;
    }
    free(s);
    if (!count_dots(filename))
        return 0;
    if (!open_file(filename))
        return 0;
    return 1;
}

char *get_word(char *s)
{
    int i = 0, start, len;
    char *r;

    // while (s[i] && (s[i] == ' ' || s[i] == '\t'))
    //     i++;
    start = i;
    if (s[i] == '\0' || s[i] == '\n')
        return NULL;
    len = 0;
    while (s[i + len] && s[i + len] != ' ' && s[i + len] != '\t' && s[i + len] != '\n')
        len++;
    r = malloc(len + 1);
    if (!r)
        return NULL;
    for (i = 0; i < len; i++)
        r[i] = s[start + i];
    r[i] = '\0';
    return r;
}

char *ft_strdup(char *s)
{
    int l = ft_strlen(s);
    char *r = malloc(l + 1);
    int i = 0;
    if (!r)
        return NULL;
    while (s[i])
    {
        r[i] = s[i];
        i++;
    }
    r[i] = '\0';
    return r;
}

char *get_path(char *line)
{
    int i = 0, len;
    char *path_start;

    while (line[i] && line[i] != ' ' && line[i] != '\t')
        i++;
    while (line[i] && (line[i] == ' ' || line[i] == '\t'))
        i++;
    path_start = line + i;
    len = ft_strlen(path_start);
    while (len > 0 && (path_start[len - 1] == '\n' || path_start[len - 1] == ' ' || path_start[len - 1] == '\t'))
        len--;
    if (len == 0)
        return NULL;
    char *path = malloc(len + 1);
    if (!path)
        return NULL;
    for (i = 0; i < len; i++)
        path[i] = path_start[i];
    path[i] = '\0';
    return path;
}

int check_path(char *path)
{
    int fd = open(path, O_RDONLY);
    free(path);
    if (fd < 0)
        return 0;
    close(fd);
    return 1;
}

int check_full(t_check check)
{
    return (check.no && check.so && check.we && check.ea && check.f && check.c);
}


char *trim(char *s)
{
    int start = 0;
    int end = ft_strlen(s) - 1;

    while (s[start] && (s[start] == ' ' || s[start] == '\t'))
        start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\n'))
        end--;

    int len = end - start + 1;
    char *res = malloc(len + 1);
    if (!res) return NULL;

    for (int i = 0; i < len; i++)
        res[i] = s[start + i];
    res[len] = '\0';
    return res;
}

int check_repeat(int fd)
{
    char *line;
    char *r;
    t_check check = {0, 0, 0, 0, 0, 0};

    line = get_next_line(fd);
    while (line)
    {
        char *trimm = trim(line);
        free(line);
        if (!trimm) {
            line = get_next_line(fd);
            continue;
        }

        r = get_word(trimm);
        if (!r) 
        { 
            free(trimm); line = get_next_line(fd); continue;
         }

        char *path = NULL;
        if (!ft_strcmp(r, "NO") || !ft_strcmp(r, "SO") || !ft_strcmp(r, "WE") || !ft_strcmp(r, "EA"))
            path = get_path(trimm);

        if (!ft_strcmp(r, "NO"))
        {
            if (check.no) { free(r); free(trimm); return 0; }
            check.no = 1;
            if (!check_path(path)) { free(r); free(trimm); return 0; }
        }
        else if (!ft_strcmp(r, "SO"))
        {
            if (check.so) { free(r); free(trimm); return 0; }
            check.so = 1;
            if (!check_path(path)) { free(r); free(trimm); return 0; }
        }
        else if (!ft_strcmp(r, "WE"))
        {
            if (check.we) { free(r); free(trimm); return 0; }
            check.we = 1;
            if (!check_path(path)) { free(r); free(trimm); return 0; }
        }
        else if (!ft_strcmp(r, "EA"))
        {
            if (check.ea) { free(r); free(trimm); return 0; }
            check.ea = 1;
            if (!check_path(path)) { free(r); free(trimm); return 0; }
        }
        else if (!ft_strcmp(r, "F"))
        {
            if (check.f) { free(r); free(trimm); return 0; }
            check.f = 1;
        }
        else if (!ft_strcmp(r, "C"))
        {
            if (check.c) { free(r); free(trimm); return 0; }
            check.c = 1;
        }

        free(r);
        free(trimm);
        line = get_next_line(fd);
    }
    if (!check_full(check))
        return 0;
    return 1;
}


int main(int argc, char **argv)
{
    if (argc != 2)
    {
        print_str("Usage: ./cub3d <map.cub>\n");
        return 0;
    }
    if (!check_file(argv[1]))
        return 0;
    int fd = open(argv[1], O_RDONLY);
    if (!check_repeat(fd))
        write(1, "0\n", 2);
    else
        write(1, "1\n", 2);
    close(fd);
    return 0;
}
