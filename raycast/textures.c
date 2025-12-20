/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 16:11:54 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/19 16:11:54 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	load_one_texture(t_data *data, t_texture *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(data->mlx, path, &tex->width,
			&tex->height);
	if (!tex->img)
	{
		print_str("Error: Failed to load texture\n");
		exit(1);
	}
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp, &tex->line_size,
			&tex->endian);
}

void	load_textures(t_data *data)
{
	load_one_texture(data, &data->tex_no, data->config.no);
	load_one_texture(data, &data->tex_so, data->config.so);
	load_one_texture(data, &data->tex_we, data->config.we);
	load_one_texture(data, &data->tex_ea, data->config.ea);
}
