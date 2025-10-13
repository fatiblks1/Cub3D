/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_mini_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 13:57:22 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/13 15:42:57 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_map_char(char c)
{
	if (c == '1' || c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == ' ')
		return (1);
	return (0);
}

int	check_in_map(t_map_config *map_config, int i, int j, int len)
{
	if (map_config->map[i][j] == '0' || map_config->map[i][j] == 'N'
		|| map_config->map[i][j] == 'E' || map_config->map[i][j] == 'S'
		|| map_config->map[i][j] == 'W')
	{
		if (i == 0 || i == map_config->height - 1 || j == 0 || j == len - 1)
			return (0);
		if (map_config->map[i - 1][j] == ' ' || map_config->map[i + 1][j] == ' '
			|| map_config->map[i][j + 1] == ' ' || map_config->map[i][j
			- 1] == ' ')
			return (0);
	}
	return (1);
}

int	check_mini_map1(t_map_config *map_config, int i, int *count_players,
		int len)
{
	int	j;

	j = 0;
	while (map_config->map[i][j])
	{
		if (!is_map_char(map_config->map[i][j]))
			return (0);
		if (map_config->map[i][j] == 'N' || map_config->map[i][j] == 'E'
			|| map_config->map[i][j] == 'S' || map_config->map[i][j] == 'W')
		{
			(*count_players)++;
			map_config->x = j + 1;
			map_config->y = i + 1;
			map_config->direction = map_config->map[i][j];
		}
		if (!check_in_map(map_config, i, j, len))
			return (0);
		j++;
	}
	return (1);
}

int	check_mini_map(t_map_config *map_config)
{
	int	i;
	int	count_players;
	int	len;

	if (!map_config || !map_config->map)
		return (0);
	i = 0;
	count_players = 0;
	while (map_config->map[i])
	{
		len = ft_strlen(map_config->map[i]);
		if (len > map_config->width)
			map_config->width = len;
		if (!check_mini_map1(map_config, i, &count_players, len))
			return (0);
		i++;
	}
	if (count_players != 1)
		return (0);
	return (1);
}
