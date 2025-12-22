/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nrais <nrais@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 22:57:05 by nrais             #+#    #+#             */
/*   Updated: 2025/12/22 22:57:07 by nrais            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*ft_strjoin(char *s1, char *s2)
{
	char	*t;
	int		i;
	int		j;
	int		a;

	if (!s1 && !s2)
		return (NULL);
	if (!s2)
		return (ft_strdup(s1));
	if (!s1)
		return (ft_strdup(s2));
	t = gar_coll(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1), 'a');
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

char	*ft_substr(char *s, int start, int len)
{
	char	*result;
	int		l1;
	int		i;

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
	result = gar_coll(sizeof(char) * (l1 + 1), 'a');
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

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_find(char *s, int c)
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
