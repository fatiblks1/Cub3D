/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 13:46:10 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/13 14:56:45 by fbelkass         ###   ########.fr       */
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
	map_config->map = add_line_to_map(&map_config->height, line,
			map_config->map);
	if (!map_config->map)
		return (0);
	return (1);
}

int	line_parser(t_check *check, char *trimm, t_map_config *map_config,
		int *start_end)
{
	char	*path;
	char	*r;

	r = get_word(trimm);
	if (!r)
		return (1);
	if (!ft_strcmp(r, "NO") || !ft_strcmp(r, "SO") || !ft_strcmp(r, "EA")
		|| !ft_strcmp(r, "WE") || !ft_strcmp(r, "F") || !ft_strcmp(r, "C"))
	{
		if (start_end[0])
			return (0);
		path = get_path(trimm);
		if (!path || !handel_directions_colors(r, path, check, map_config))
			return (0);
	}
	else if (trimm[0] == '1' || trimm[0] == '0')
	{
		start_end[0] = 1;
		if (!handel_map(trimm, map_config))
			return (0);
	}
	return (1);
}

int	check_map(int fd, t_map_config *map_config)
{
	char	*line;
	t_check	check;
	int		start_end[2];
	char	*trimm;

	line = get_next_line(fd);
	initialize(&check, start_end);
	while (line)
	{
		trimm = trim_line(line);
		if (!trimm || !trimm[0])
		{
			if (start_end[0])
				start_end[1] = 1;
		}
		else if (start_end[1])
			return (0);
		else if (!line_parser(&check, trimm, map_config, start_end))
			return (0);
		line = get_next_line(fd);
	}
	if (!check.no || !check.so || !check.we || !check.ea || !check.f
		|| !check.c)
		return (0);
	return (1);
}
