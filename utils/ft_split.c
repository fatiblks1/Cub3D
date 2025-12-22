/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 19:20:23 by fbelkass          #+#    #+#             */
/*   Updated: 2025/12/22 19:31:58 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	**free_splitted(char **splitted, int i)
{
	while (i >= 0)
		free(splitted[i--]);
	free(splitted);
	return (NULL);
}

int	count(char *s, char c)
{
	int	i;
	int	j;

	j = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != c && (i == 0 || s[i - 1] == c))
			j++;
		i++;
	}
	return (j);
}

char	**copy(char *s, char c, char **r)
{
	int	i;
	int	start;
	int	l;

	i = 0;
	l = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		start = i;
		while (s[i] && s[i] != c)
			i++;
		if (i > start)
		{
			r[l] = ft_substr(s, start, i - start);
			if (!r[l])
				return (free_splitted(r, l));
			l++;
		}
	}
	r[l] = NULL;
	return (r);
}

char	**ft_split(char *s, char c)
{
	char	**r;

	if (!s)
		return (NULL);
	r = gar_coll((count(s, c) + 1) * sizeof(char *), 'a');
	if (!r)
		return (NULL);
	return (copy(s, c, r));
}
