
#include "../cub3d.h"

char	*get_word(char *s)
{
	int		i;
	char	*r;

	i = 0;
	while (*s && (*s == ' ' || *s == '\t' || *s == '\n'))
		s++;
	while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\n')
		i++;
	r = gar_coll(i + 1, 'a');
	if (!r)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\n')
	{
		r[i] = s[i];
		i++;
	}
	r[i] = '\0';
	return (r);
}

char	*get_path(char *line)
{
	int	i;

	i = 0;
	line = trim_line(line);
	while (line[i] && line[i] != ' ' && line[i] != '\t')
		i++;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (!line[i])
		return (NULL);
	return (ft_strdup(line + i));
}

int	check_path(char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	
	if (fd < 0)
		return (0);
	close(fd);
	return (1);
}

int count_comas(char *s)
{
	int i;
	int c;

	c = 0;
	i = 0;

	while (s[i])
	{
		if(s[i] == ',')
			c++;
		i++;
	}
	if(c > 2)
		return(0);
	return(1);
	
}

int	check_color(char *color, int *value)
{
	char	**colors;
	char	*color_trimmed;
	int		i;
	int		rgb[3];

	if(!count_comas(color))
		return(0);
	colors = ft_split(color, ',');
	if (!colors || !colors[0] || !colors[1] || !colors[2] || colors[3])
		return (0);
	i = 0;
	while (i < 3)
	{
		color_trimmed = trim_line(colors[i]);
		if (!color_trimmed || !is_num(color_trimmed))
			return (0);
		rgb[i] = ft_atoi(color_trimmed);
		if (rgb[i] < 0 || rgb[i] > 255)
			return (0);
		i++;
	}
	*value = ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
	return (1);
}

void	initialize(t_check *check, int *start_end)
{
	start_end[0] = 0;
	start_end[1] = 0;
	check->we = 0;
	check->so = 0;
	check->no = 0;
	check->ea = 0;
	check->f = 0;
	check->c = 0;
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