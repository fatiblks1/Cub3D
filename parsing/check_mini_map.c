/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_mini_map.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 13:57:22 by fbelkass          #+#    #+#             */
/*   Updated: 2025/11/29 19:54:59 by nrais            ###   ########.fr       */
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



//i have to redo it
void	rectangle_map(t_map_config *map_config)
{
    int i;
    int max_width;
    char *new_line;
    int current_len;

    // 1. Find Max Width
    max_width = 0;
    i = 0;
    while (i < map_config->height)
    {
        current_len = ft_strlen(map_config->map[i]);
        if (current_len > max_width)
            max_width = current_len;
        i++;
    }
    
    // Store max_width if your struct needs it (optional)
    // map_config->width = max_width; 

    // 2. Iterate and Pad
    i = 0;
    while (i < map_config->height)
    {
        current_len = ft_strlen(map_config->map[i]);
        if (current_len < max_width)
        {
            // Allocate new line: max_width chars + 1 for null terminator
            new_line = gar_coll(max_width + 1,'a'); 
            
            // Copy original content and pad with spaces
            ft_memcpy(new_line, map_config->map[i], current_len);
            ft_memset(new_line + current_len, ' ', max_width - current_len);
            new_line[max_width] = '\0';

            // Replace the old line pointer
            map_config->map[i] = new_line;
        }
        i++;
    }
}

int	check_in_map(t_map_config *map_config, int i, int j, int len)
{
	if (map_config->map[i][j] == '0' || map_config->map[i][j] == 'N'
		|| map_config->map[i][j] == 'E' || map_config->map[i][j] == 'S'
		|| map_config->map[i][j] == 'W')
	{
		if (i == 0 || i == map_config->height - 1 || j == 0 || j == len - 1)
			return (0);
		//here i have to rectangle the map by adding the spaces by first i have to check if the mape is surounded by 1
		rectangle_map(map_config);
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
			map_config->x = j + 0.25;
			map_config->y = i + 0.25;//check this 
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
