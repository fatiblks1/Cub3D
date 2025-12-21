/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 21:24:59 by nrais             #+#    #+#             */
/*   Updated: 2025/12/21 05:31:56 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*ft_strdup(const char *src)
{
	char	*d;
	size_t	i;

	i = 0;
	d = (char *)malloc(ft_strlen(src) + 1);
	if (!d)
		return (0);
	while (src[i])
	{
		d[i] = src[i];
		i++;
	}
	d[i] = '\0';
	return (d);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*t;
	size_t	i;
	size_t	j;
	size_t	a;

	if (!s1 && !s2)
		return (NULL);
	if (!s2)
		return (ft_strdup(s1));
	if (!s1)
		return (ft_strdup(s2));
	t = (char *)malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!t)
		return (NULL);
	i = 0;
	j = 0;
	a = 0;
	while (i < ft_strlen(s1))
		t[i++] = s1[a++];
	a = 0;
	while (j < ft_strlen(s2))
		t[i + j++] = s2[a++];
	t[i + j] = '\0';
	return (t);
}

char	*ft_substr(const char *s, unsigned int start, size_t len)
{
	char	*result;
	size_t	l1;
	size_t	i;

	if (!s)
		return (NULL);
	if (start >= ft_strlen(s))
		return (ft_strdup(""));
	if (start + len > ft_strlen(s))
		l1 = ft_strlen(s) - start;
	else
		l1 = len;
	if (l1 == 0)
		return (ft_strdup(""));
	result = (char *)malloc(sizeof(char) * (l1 + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (i < l1 && i < ft_strlen(s))
	{
		result[i] = s[i + start];
		i++;
	}
	result[i] = '\0';
	return (result);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_find(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return (1);
		i++;
	}
	return (0);
}
