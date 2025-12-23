/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 22:57:21 by nrais             #+#    #+#             */
/*   Updated: 2025/12/23 02:55:36 by nrais            ###   ########.fr       */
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
	1 && (new = gar_coll(BUFFER_SIZE + 1, 'a'), byte_read = 1);
	if (!buffer || !new)
		return (NULL);
	while (byte_read > 0)
	{
		byte_read = read(fd, new, BUFFER_SIZE);
		if (byte_read == -1)
			return (NULL);
		new[byte_read] = '\0';
		temp = ft_strdup(buffer);
		buffer = ft_strjoin(temp, new);
		if (!buffer)
			return (NULL);
		if (ft_find(new, '\n'))
			break ;
	}
	return (buffer);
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
		return (buffer = NULL, NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_substr(buffer, 0, i + (buffer[i] == '\n'));
	if (!line)
		return (buffer = NULL, NULL);
	temp = ft_strdup(buffer + i + (buffer[i] == '\n'));
	if (!temp)
		return (buffer = NULL, NULL);
	return (buffer = temp, line);
}
