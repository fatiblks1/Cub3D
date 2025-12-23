/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 19:22:51 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/23 14:30:01 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	initialize(t_check *check)
{
	check->start_end[0] = 0;
	check->start_end[1] = 0;
	check->we = 0;
	check->so = 0;
	check->no = 0;
	check->ea = 0;
	check->f = 0;
	check->c = 0;
}

int	is_map_char(char c)
{
	if (c == '1' || c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == ' ')
		return (1);
	return (0);
}

char	*trimi_l9dam(char *s)
{
	int		len;
	char	*r;
	int		i;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len
				- 1] == '\n'))
		len--;
	r = gar_coll(len + 1, 'a');
	if (!r)
		return (NULL);
	i = 0;
	while (i < len)
	{
		r[i] = s[i];
		i++;
	}
	r[i] = '\0';
	return (r);
}

