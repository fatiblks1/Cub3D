/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 14:18:59 by fbelkass          #+#    #+#             */
/*   Updated: 2025/10/05 15:09:25 by fbelkass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"




char	*ft_substr(char *s, int start, int len)
{
	char	*r;
	int	i;
	int	slen;

	if (!s)
		return (NULL);
	if (start > ft_strlen(s) || len == 0)
		return (ft_strdup(""));
	if (ft_strlen(s) - start < len)
		slen = ft_strlen(s) - start;
	else
		slen = len;
	r = (char *)malloc((slen + 1) * sizeof(char));
	if (!r)
		return (NULL);
	i = 0;
	while (i < slen)
	{
		r[i] = s[start + i];
		i++;
	}
	r[i] = '\0';
	return (r);
}


char	**free_splitted(char **splitted, int i)
{
	while (i >= 0)
		free(splitted[i--]);
	free(splitted);
	return (NULL);
}

int	count(char *s, char c)
{
	size_t	i;
	size_t	j;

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
	r = (char **)malloc((count(s, c) + 1) * sizeof(char *));
	if (!r)
		return (NULL);
	return (copy(s, c, r));
}
