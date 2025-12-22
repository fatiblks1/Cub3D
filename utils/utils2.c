/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 19:22:45 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/22 19:22:46 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*trim_line(char *line)
{
	int		start;
	int		end;
	int		len;
	char	*r;

	start = 0;
	end = ft_strlen(line) - 1;
	while (line[start] && (line[start] == ' ' || line[start] == '\t'
			|| line[start] == '\n'))
		start++;
	while (end >= start && (line[end] == ' ' || line[end] == '\t'
			|| line[end] == '\n'))
		end--;
	len = end - start + 1;
	r = gar_coll(len + 1, 'a');
	if (!r)
		return (NULL);
	end = 0;
	while (end < len)
	{
		r[end] = line[start + end];
		end++;
	}
	r[len] = '\0';
	return (r);
}

int	is_num(char *num)
{
	int	i;

	i = 0;
	if (!num || !num[0])
		return (0);
	while (num[i])
	{
		if (num[i] < '0' || num[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

char	**add_line_to_map(int *height, char *line, char **map)
{
	char	**tmp;
	int		i;

	tmp = gar_coll(sizeof(char *) * (*height + 2), 'a');
	if (!tmp)
		return (NULL);
	i = 0;
	while (i < *height)
	{
		tmp[i] = map[i];
		i++;
	}
	tmp[*height] = ft_strdup(line);
	tmp[*height + 1] = NULL;
	(*height)++;
	return (tmp);
}

void	*ft_memset(void *pointer, int value, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		((unsigned char *)pointer)[i] = (unsigned char)value;
		i++;
	}
	return (pointer);
}

void	*ft_memcpy(void *dest, void *src, int n)
{
	int	i;

	i = 0;
	if (!dest && !src)
		return (NULL);
	if (dest != src)
	{
		while (i < n)
		{
			((char *)dest)[i] = ((char *)src)[i];
			i++;
		}
	}
	return (dest);
}
