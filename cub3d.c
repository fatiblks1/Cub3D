/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:08:37 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/08 16:08:41 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
//print the map config
void	print_map(t_map_config *map_config)
{
	int	i;
	int	j;

	if (!map_config)
	{
		printf("Map config is NULL\n");
		return ;
	}
	printf("=== Map Configuration ===\n");
	printf("NO: %s\n", map_config->no ? map_config->no : "(null)");
	printf("SO: %s\n", map_config->so ? map_config->so : "(null)");
	printf("WE: %s\n", map_config->we ? map_config->we : "(null)");
	printf("EA: %s\n", map_config->ea ? map_config->ea : "(null)");
	printf("Floor color (F): %d\n", map_config->f);
	printf("Ceiling color (C): %d\n", map_config->c);
	printf("Width: %d\n", map_config->width);
	printf("Height: %d\n", map_config->height);
	printf("Player position: x = %d, y = %d\n", map_config->x, map_config->y);
	printf("Player direction: %c\n", map_config->direction);
	printf("\n=== MAP ===\n");
	if (!map_config->map)
	{
		printf("(Map is NULL)\n");
		return ;
	}
	i = 0;
	while (i < map_config->height)
	{
		j = 0;
		while (map_config->map[i][j])
		{
			write(1, &map_config->map[i][j], 1);
			j++;
		}
		write(1, "\n", 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_map_config	map_config;
	t_data data;
	int				fd;

	if (argc != 2)
	{
		print_str("Usage: ./cub3d <map.cub>\n");
		return (1);
	}
	if (!check_file(argv[1]))
	{
		print_str("Usage: ./cub3d <map.cub>\n");
		return (1);
	}
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	map_config.map = NULL;
	map_config.height = 0;
	map_config.width = 0;
	map_config.no = NULL;
	map_config.so = NULL;
	map_config.we = NULL;
	map_config.ea = NULL;
	if (!check_map(fd, &map_config))
	{
		print_str("Error: Invalid map configuration.\n");
		gar_coll(0, 'f');
		close(fd);
		return (1);
	}
	print_str("Map configuration seems OK.\n");
	if (!check_mini_map(&map_config))
	{
		print_str("Error: Mini-map is not valid (not closed or invalid chars).\n");
		gar_coll(0, 'f');
		close(fd);
		return (1);
	}
	print_map(&map_config);
	print_str("Mini-map validation passed.\n");
	// raycast(data);
	init_window(&data , &map_config);
	init_player(&data , &map_config);
    mlx_loop_hook(data.mlx, game, &data);
    mlx_loop(data.mlx);
	////
	gar_coll(0, 'f');
	close(fd);
	
	return (0);
}
