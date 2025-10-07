/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:08:37 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/07 17:28:20 by fbelkass         ###   ########.fr       */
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
        if(s1[i] != s2[i])
            return(1);
        i++;
    }
    return(0);
}

void print_str(char *s)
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
    
    if (read(fd, buffer, 1) <= 0)
    {
        close(fd);
        return(0);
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


char	*ft_strdup(char *s)
{
	int	l;
	int	i;
	char	*r;

	i = 0;
	l = ft_strlen(s);
	r = (char *)malloc((l + 1) * sizeof(char));
	if (!r)
	{
		return (NULL);
	}
	while (s[i])
	{
		r[i] = s[i];
		i++;
	}
	r[i] = '\0';
	return (r);
}

char *get_path(char *line)
{
    int i;

    i = 0;
    while(line[i] && line[i] != ' ' && line[i] != '\t')
        i++;
    while(line[i] && (line[i] == ' ' || line[i] == '\t'))
        i++;
    if(!line[i])
        return(NULL);
    return(ft_strdup(line + i));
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


int	ft_atoi(char *str)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			sign *= -1;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		if (result > (LLONG_MAX - (str[i] - '0')) / 10)
		{
			if (sign == -1)
				return (0);
			return (-1);
		}
		result = result * 10 + (str[i++] - '0');
	}
	return (result * sign);
}


char *trim_line(char *line)
{
    int start;
    int end;
    int len;
    char *r;

    start = 0;
    end = ft_strlen(line) - 1;
    while(line[start] && (line[start] == ' ' || line[start] == '\t'))
        start++;
    while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\n'))
        end--;
    len = end - start + 1;
    r = malloc(len + 1);
    if(!r)
        return(NULL);
    end = 0;
    while(end < len)
    {
        r[end] = line[start + end];
        end++;
    }
    r[len] = '\0';
    return(r);
}

int is_num(char *num)
{
    int i;

    i = 0;
    if(!num || !num[0])
        return(0);
    while (num[i])
    {
        if(num[i] < '0' || num[i] > '9')
            return(0);
        i++;
    }
    return(1);
}

int check_color(char *color)
{
    char **colors;
    int r;
    int g;
    int b;

    colors = ft_split(color,',');
    if(!colors || !colors[0] || !colors[1] || !colors[2] || colors[3]) 
        return(0);
    if(!is_num(colors[0]) || !is_num(colors[1]) || !is_num(colors[2]))
        return(0);
    r = ft_atoi(colors[0]);
    g = ft_atoi(colors[1]);
    b =ft_atoi(colors[2]);
    if(r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        return(0);
    return(1);
}
 
char **add_line_to_map(int *height,char *line,char **map)
{
    char **tmp;
    int i;

    tmp = malloc(sizeof(char *)*(*height + 2));
    if(!tmp)
        return(NULL);
    i = 0;
    while (i < *height)
    {
        tmp[i] = map[i];
        i++;
    }
    tmp[*height] = ft_strdup(line);
    tmp[*height + 1] = NULL;
    if(map)
        free(map);
    (*height)++;
    return(tmp);
    
    
}

int handel_map(char *line)
{
    static int height;
    char **map;

    map = NULL;
    map = add_line_to_map(&height,line,map);
    if(!map)
        return(0);
    return(1);
}


int check_map(int fd)
{
    char *line;
    char *r;
    t_check check;
    char *trimm;
    char *path;
    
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
        trimm = trim_line(line);
        free(line);
        if(!trimm)
        {
            line = get_next_line(fd);
            continue;
        }
        r = get_word(trimm);
        if(!r)
        {
            free(trimm);
            line = get_next_line(fd);
            continue;
        }
        if(!ft_strcmp(r,"NO") || !ft_strcmp(r,"SO") || !ft_strcmp(r,"WE") || !ft_strcmp(r,"EA") || !ft_strcmp(r,"F") || !ft_strcmp(r,"C"))
            path = get_path(trimm);
        if(!ft_strcmp(r,"NO"))
        {
            if(check.no == 1)
            {
                free(r);
                free(trimm);
                return(0);
            }
            check.no = 1;
            if(!check_path(path))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        else if(!ft_strcmp(r,"SO"))
        {
           if(check.so == 1)
            {
                free(r);
                free(trimm);
                return(0);
            }
            check.so = 1;
            if(!check_path(path))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        else if (!ft_strcmp(r,"WE"))
        {
            if(check.we == 1)
            {
                free(r);
                free(trimm);
                return(0);
            }
            check.we = 1;
            if(!check_path(path))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        else if (!ft_strcmp(r,"EA"))
        {
            if(check.ea == 1)
            {
                free(r);
                free(trimm);
                return(0);
            }
            check.ea = 1;
            if(!check_path(path))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        else if (!ft_strcmp(r,"F"))
        {
            if(check.f == 1)
            {
                free(r);
                free(trimm);
                return(0);
            }
            check.f = 1;
            if(!check_color(path))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        else if (!ft_strcmp(r,"C"))
        {
            if(check.c == 1)
            {
                free(r);
                free(trimm);
                return(0);
            }
            check.c = 1;
            if(!check_color(path))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        else if(trimm[0] && (trimm[0] == '1' || trimm[0] == '0'))
        {
            if(!handel_map(trimm))
            {
                free(r);
                free(trimm);
                return(0);
            }
            free(path);
        }
        free(trimm);
        free(r);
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
    if(!check_map(fd))
    {
        write(1,"0\n",2);
    }
    else
        write(1,"1\n",2);
    close(fd);
}
