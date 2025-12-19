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


char *trimi_l9dam(char *s)
{
	int len;
	char *r;
	int i;

	if(!s)
		return(NULL);
	len = ft_strlen(s);
	while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\n'))
		len--;
	r = gar_coll(len + 1,'a');
	if(!r)
		return(NULL);
	i = 0;
	while (i < len)
	{
		r[i] = s[i];
		i++;
	}
	r[i] = '\0';
	return(r);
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


int pars1(char *r,char *line,t_check *check,t_map_config *map_config)
{
	char *path;

	if (check->start_end[0])
			return (0);
	path = get_path(line);
	if (!path || !handel_directions_colors(r, path, check, map_config))
		return (0);
	return(1);
}

int pars2(char *line,t_check *check,t_map_config *map_config)
{
	char *n;

	if (check->start_end[1])
		return (0);
	check->start_end[0] = 1;
	n=trimi_l9dam(line);
	if(!check_line(n))
		return(0);
	if (!handel_map(n, map_config))
		return (0);
	return(1);
}

int pars3(char *line,t_check *check)
{
	char *new = trim_line(line);
	if (!new || !new[0])
	{
		if (check->start_end[0])
			check->start_end[1] = 1; // i have to trimm after the map and check after map
	}
	else if (check->start_end[1] || (new && new[0]))
		return (0);
	return(1);
}

int	line_parser(t_check *check, char *line, t_map_config *map_config)
{
	char	*r;

	r = get_word(line);
	if (!r)
		return (0);
	if (!ft_strcmp(r, "NO") || !ft_strcmp(r, "SO") || !ft_strcmp(r, "EA")
		|| !ft_strcmp(r, "WE") || !ft_strcmp(r, "F") || !ft_strcmp(r, "C"))
	{
		if(!pars1(r,line,check,map_config))
			return(0);
	}
	else if (r[0] == '1' || r[0] == '0')
	{
		if(!pars2(line,check,map_config))
			return(0);
	}
	else
	{
		if(!pars3(line,check))
			return(0);
	}
	return (1);
}



int	check_map(int fd, t_map_config *map_config)
{
	char	*line;
	t_check	check;

	line = get_next_line(fd);
	initialize(&check);
	while (line)
	{
		if (!line_parser(&check, line, map_config))
			return (0);
		line = get_next_line(fd);
	}
	if (!check.no || !check.so || !check.we || !check.ea || !check.f
		|| !check.c)
		return (0);
	return (1);
}
