/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 16:12:04 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/19 16:12:04 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */




#include "../cub3d.h"

int	count_dots(char *filename)
{
	int	c;
	int	i;

	i = 0;
	c = 0;
	while (filename[i])
	{
		if (filename[i] == '.')
			c++;
		i++;
	}
	if (c != 1)
		return (0);
	return (1);
}

int	open_file(char *filename)
{
	int		fd;
	char	buffer[1];

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		print_str("couldn't open the file.\n");
		return (0);
	}
	if (read(fd, buffer, 1) < 0)
	{
		close(fd);
		return (0);
	}
	close(fd);
	return (1);
}

int	check_file(char *filename)
{
	int		c;
	char	*s;
	int		i;

	s = gar_coll(5, 'a');
	if (!s)
		return (0);
	c = ft_strlen(filename) - 4;
	i = 0;
	while (i < 4)
	{
		s[i] = filename[c + i];
		i++;
	}
	s[i] = '\0';
	if (ft_strcmp(s, ".cub"))
	{
		return (0);
	}
	if (!count_dots(filename))
		return (0);
	if (!open_file(filename))
		return (0);
	return (1);
}
