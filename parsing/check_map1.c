/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 16:12:07 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/19 16:12:07 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "../cub3d.h"


int	handel_directions_colors1(char *r, char *path, t_check *check,
    t_map_config *map_config)
{
if (!ft_strcmp(r, "EA"))
{
    if (check->ea == 1 || !check_path(path))
        return (0);
    check->ea = 1;
    map_config->ea = ft_strdup(path);
}
else if (!ft_strcmp(r, "F"))
{
    if (check->f == 1 || !check_color(path, &map_config->f))
        return (0);
    check->f = 1;
}
else if (!ft_strcmp(r, "C"))
{
    if (check->c == 1 || !check_color(path, &map_config->c))
        return (0);
    check->c = 1;
}
return (1);
}

int	handel_directions_colors(char *r, char *path, t_check *check,
    t_map_config *map_config)
{
    if (!ft_strcmp(r, "NO"))
    {
        if (check->no == 1 || !check_path(path))
            return (0);
        check->no = 1;
        map_config->no = ft_strdup(path);
    }
    else if (!ft_strcmp(r, "SO"))
    {
        if (check->so == 1 || !check_path(path))
            return (0);
        check->so = 1;
        map_config->so = ft_strdup(path);
    }
    else if (!ft_strcmp(r, "WE"))
    {
        if (check->we == 1 || !check_path(path))
            return (0);
        check->we = 1;
        map_config->we = ft_strdup(path);
    }
    else if (!handel_directions_colors1(r, path, check, map_config))
        return (0);
    return (1);
}

int	handel_map(char *line, t_map_config *map_config)
{
    if (line && line[0] == '\n')
        return (1);
    map_config->map = add_line_to_map(&map_config->height, line,
            map_config->map);
    if (!map_config->map)
        return (0);
    return (1);
}


int check_line(char *line)
{
    int i;

    i = 0;
    while (line[i])
    {
        if(line[i] == '1' || line[i] == '0' || line[i] == ' ' || line[i] == 'N' || line[i] == 'E'
            || line[i] == 'S' || line[i] == 'W' || line[i] == '\n')
                i++;
        else
            return(0);
    }
    return(1);
}
