/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 20:02:31 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/23 03:05:45 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	config_init(t_map_config map_config)
{
	map_config.map = NULL;
	map_config.height = 0;
	map_config.width = 0;
	map_config.no = NULL;
	map_config.so = NULL;
	map_config.we = NULL;
	map_config.ea = NULL;
}

int	check_args_file(char *file, int nb)
{
	if (nb != 2)
	{
		print_str("Usage: ./cub3d <map.cub>\n");
		return (0);
	}
	if (!check_file(file))
	{
		print_str("Error: smthg wrong with the file\n");
		print_str("Usage: ./cub3d <map.cub>\n");
		return (0);
	}
	return (1);
}

int	check_config_and_map(int fd, t_map_config *map_config)
{
	if (!check_map(fd, map_config))
	{
		print_str("Error: Invalid map configuration.\n");
		gar_coll(0, 'f');
		close(fd);
		return (0);
	}
	print_str("Map configuration seems OK.\n");
	if (!check_mini_map(map_config))
	{
		print_str("Error: Mini-map is not valid\n");
		gar_coll(0, 'f');
		close(fd);
		return (0);
	}
	print_str("Mini-map validation passed.\n");
	return (1);
}

int	main(int argc, char **argv)
{
	t_map_config	map_config;
	t_data			data;
	int				fd;

	if (!check_args_file(argv[1], argc))
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	if (!check_config_and_map(fd, &map_config))
		return (1);
	if (init_window(&data, &map_config) == 1)
	{
		gar_coll(0, 'f');
		close(fd);
		return (1);
	}
	init_player(&data, &map_config);
	mlx_loop_hook(data.mlx, game, &data);
	mlx_loop(data.mlx);
	gar_coll(0, 'f');
	close(fd);
	return (0);
}
