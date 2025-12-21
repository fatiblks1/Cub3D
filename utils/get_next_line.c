/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 16:43:40 by nrais             #+#    #+#             */
/*   Updated: 2025/12/21 05:32:08 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static char	*read_and_save(int fd, char *buffer)
{
	char	*new;
	char	*temp;
	ssize_t	byte_read;

	if (!buffer)
		buffer = ft_strdup("");
	1 && (new = (char *)malloc((size_t)BUFFER_SIZE + 1), byte_read = 1);
	if (!buffer || !new)
		return (free(buffer), free(new), NULL);
	while (byte_read > 0)
	{
		byte_read = read(fd, new, BUFFER_SIZE);
		if (byte_read == -1)
			return (free(buffer), free(new), NULL);
		new[byte_read] = '\0';
		temp = ft_strdup(buffer);
		free(buffer);
		buffer = ft_strjoin(temp, new);
		free(temp);
		if (!buffer)
			return (free(new), NULL);
		if (ft_find(new, '\n'))
			break ;
	}
	return (free(new), buffer);
}

char	*get_next_line(int fd)
{
	char		*line;
	char		*temp;
	static char	*buffer;
	int			i;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE > INT_MAX)
		return (NULL);
	buffer = read_and_save(fd, buffer);
	if (!buffer || *buffer == '\0')
		return (free(buffer), buffer = NULL, NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_substr(buffer, 0, i + (buffer[i] == '\n'));
	if (!line)
		return (free(buffer), buffer = NULL, NULL);
	temp = ft_strdup(buffer + i + (buffer[i] == '\n'));
	if (!temp)
		return (free(line), free(buffer), buffer = NULL, NULL);
	return (free(buffer), buffer = temp, line);
}
