/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 12:07:46 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/13 14:27:32 by fbelkass         ###   ########.fr       */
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
	while (line[start] && (line[start] == ' ' || line[start] == '\t'))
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
