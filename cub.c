/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* cub3d.c                                            :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: fbelkass <fbelkass@student.42.fr>          +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2025/09/30 14:08:37 by fbelkass          #+#    #+#             */
/* Updated: 2025/10/10 15:07:00 by fbelkass         ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "cub3d.h"


int	ft_strlen(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] || s2[i])
	{
		if (s1[i] != s2[i])
			return (1);
		i++;
	}
	return (0);
}

void	print_str(char *s)
{
	if (s)
		write(1, s, ft_strlen(s));
}

char	*ft_strdup(char *s)
{
	int		l;
	int		i;
	char	*r;

	if (!s)
		return (NULL);
	i = 0;
	l = ft_strlen(s);
	r = (char *)malloc((l + 1) * sizeof(char));
	if (!r)
		return (NULL);
	while (s[i])
	{
		r[i] = s[i];
		i++;
	}
	r[i] = '\0';
	return (r);
}

int	ft_atoi(char *str)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			sign *= -1;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		if (result > (LLONG_MAX - (str[i] - '0')) / 10)
		{
			if (sign == -1)
				return (0);
			return (-1);
		}
		result = result * 10 + (str[i++] - '0');
	}
	return (result * sign);
}


/*
** =============================================================================
** FILE & SYNTAX VALIDATION
** =============================================================================
*/

int	count_dots(char *filename)
{
	int	c;
	int	i;

	i = 0;
	c = 0;
	while (filename[i])
	{
		if (filename[i] == '.')
			c++;
		i++;
	}
	return (c == 1);
}

int	open_file(char *filename)
{
	int		fd;
	char	buffer[1];

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		print_str("Error\nCould not open file.\n");
		return (0);
	}
	if (read(fd, buffer, 1) <= 0)
	{
		close(fd);
		print_str("Error\nFile is empty or cannot be read.\n");
		return (0);
	}
	close(fd);
	return (1);
}

int	check_file(char *filename)
{
	char	*extension;
	int		len;

	if (!filename)
		return (0);
	len = ft_strlen(filename);
	if (len < 5)
		return (0);
	extension = filename + len - 4;
	if (ft_strcmp(extension, ".cub") != 0)
	{
		print_str("Error\nInvalid file extension. Must be '.cub'.\n");
		return (0);
	}
	if (!count_dots(filename))
	{
		print_str("Error\nInvalid filename format.\n");
		return (0);
	}
	if (!open_file(filename))
		return (0);
	return (1);
}


/*
** =============================================================================
** CONFIGURATION PARSING
** =============================================================================
*/

char	*get_word(char *s)
{
	int		i;
	char	*r;

	i = 0;
	while (s[i] && s[i] != ' ' && s[i] != '\t' && s[i] != '\n')
		i++;
	r = malloc(i + 1);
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
	while (line[i] && line[i] != ' ' && line[i] != '\t')
		i++;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (!line[i])
		return (NULL);
	return (ft_strdup(line + i));
}

char	*trim_line(char *line)
{
	int		start;
	int		end;
	char	*r;
	int		i;

	if (!line)
		return (NULL);
	start = 0;
	while (line[start] && (line[start] == ' ' || line[start] == '\t'))
		start++;
	end = ft_strlen(line) - 1;
	while (end >= start && (line[end] == ' ' || line[end] == '\t'
			|| line[end] == '\n'))
		end--;
	r = malloc(end - start + 2);
	if (!r)
		return (NULL);
	i = 0;
	while (start <= end)
		r[i++] = line[start++];
	r[i] = '\0';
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

// CORRECTED check_color function
int	check_color(char *color_str)
{
	char	**colors;
	char	*trimmed_color;
	int		rgb[3];
	int		i;
	int		is_valid;

	colors = ft_split(color_str, ',');
	if (!colors || !colors[0] || !colors[1] || !colors[2] || colors[3])
		return (0); // Must have exactly 3 components
	is_valid = 1;
	i = 0;
	while (i < 3)
	{
		trimmed_color = trim_line(colors[i]);
		if (!is_num(trimmed_color))
			is_valid = 0;
		else
		{
			rgb[i] = ft_atoi(trimmed_color);
			if (rgb[i] < 0 || rgb[i] > 255)
				is_valid = 0;
		}
		free(trimmed_color);
		free(colors[i]);
		i++;
	}
	free(colors);
	return (is_valid);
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


/*
** =============================================================================
** MAP HANDLING
** =============================================================================
*/

char	**add_line_to_map(int *height, char *line, char **map)
{
	char	**tmp;
	int		i;

	tmp = malloc(sizeof(char *) * (*height + 2));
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
	if (map)
		free(map);
	(*height)++;
	return (tmp);
}

int	handel_map(char *line, t_map_config *map_config)
{
	map_config->map = add_line_to_map(&map_config->height, line,
			map_config->map);
	if (!map_config->map)
		return (0);
	return (1);
}

int	handel_directions_colors(char *r, char *path, t_check *check,
		t_map_config *map_config)
{
	if (!ft_strcmp(r, "NO"))
	{
		if (check->no == 1 || !check_path(path)) return (0);
		check->no = 1;
		map_config->no = ft_strdup(path);
	}
	else if (!ft_strcmp(r, "SO"))
	{
		if (check->so == 1 || !check_path(path)) return (0);
		check->so = 1;
		map_config->so = ft_strdup(path);
	}
	else if (!ft_strcmp(r, "WE"))
	{
		if (check->we == 1 || !check_path(path)) return (0);
		check->we = 1;
		map_config->we = ft_strdup(path);
	}
	else if (!ft_strcmp(r, "EA"))
	{
		if (check->ea == 1 || !check_path(path)) return (0);
		check->ea = 1;
		map_config->ea = ft_strdup(path);
	}
	else if (!ft_strcmp(r, "F"))
	{
		if (check->f == 1 || !check_color(path)) return (0);
		check->f = 1;
	}
	else if (!ft_strcmp(r, "C"))
	{
		if (check->c == 1 || !check_color(path)) return (0);
		check->c = 1;
	}
	else
		return (0); // Unknown identifier
	return (1);
}

int	check_map(int fd, t_map_config *map_config)
{
	char	*line;
	char	*r;
	t_check	check;
	char	*trimm;
	char	*path;
	int		map_started;

	check = (t_check){0};
	map_started = 0;
	line = get_next_line(fd);
	while (line)
	{
		trimm = trim_line(line);
		free(line);
		if (!trimm || !trimm[0]) // Skip empty lines
		{
			free(trimm);
			line = get_next_line(fd);
			continue ;
		}
		r = get_word(trimm);
		if (!ft_strcmp(r, "NO") || !ft_strcmp(r, "SO") || !ft_strcmp(r, "WE")
			|| !ft_strcmp(r, "EA") || !ft_strcmp(r, "F") || !ft_strcmp(r, "C"))
		{
			if (map_started) // Error: config found after map started
				return (0);
			path = get_path(trimm);
			if (!path || !handel_directions_colors(r, path, &check, map_config))
			{
				free(path); free(trimm); free(r);
				return (0);
			}
			free(path);
		}
		else if (trimm[0] == '1' || trimm[0] == '0' || trimm[0] == ' ')
		{
			map_started = 1;
			if (!handel_map(trimm, map_config))
			{
				free(r); free(trimm);
				return (0);
			}
		}
		else // Invalid line found
		{
			free(r); free(trimm);
			return (0);
		}
		free(trimm);
		free(r);
		line = get_next_line(fd);
	}
	if (!check.no || !check.so || !check.we || !check.ea || !check.f || !check.c)
		return (0);
	return (1);
}


/*
** =============================================================================
** MINI-MAP VALIDATION
** =============================================================================
*/

int	is_map_char(char c)
{
	return (c == '1' || c == '0' || c == 'N' || c == 'S' || c == 'E'
		|| c == 'W' || c == ' ');
}

int	check_mini_map(t_map_config *map_config)
{
	int	i;
	int	j;
	int	count_players;
	int	len;

	if (!map_config || !map_config->map)
		return (0);
	i = 0;
	count_players = 0;
	while (map_config->map[i])
	{
		j = 0;
		len = ft_strlen(map_config->map[i]);
		while (map_config->map[i][j])
		{
			if (!is_map_char(map_config->map[i][j]))
				return (0);
			if (map_config->map[i][j] == 'N' || map_config->map[i][j] == 'E' ||
				map_config->map[i][j] == 'S' || map_config->map[i][j] == 'W')
				count_players++;
			if (map_config->map[i][j] == '0' || map_config->map[i][j] == 'N' ||
				map_config->map[i][j] == 'E' || map_config->map[i][j] == 'S' ||
				map_config->map[i][j] == 'W')
			{
				if (i == 0 || i == map_config->height - 1 || j == 0 || j >= len -1)
					return (0);
				if (j >= ft_strlen(map_config->map[i - 1])
					|| j >= ft_strlen(map_config->map[i + 1]))
					return (0); // Ragged map check
				if (map_config->map[i - 1][j] == ' ' || map_config->map[i + 1][j] == ' '
					|| map_config->map[i][j + 1] == ' ' || map_config->map[i][j - 1] == ' ')
					return (0);
			}
			j++;
		}
		i++;
	}
	if (count_players != 1)
		return (0);
	return (1);
}

void	print_map(t_map_config *map_config)
{
	int	i;

	if (!map_config || !map_config->map)
		return ;
	i = 0;
	print_str("--- MAP DATA ---\n");
	while (i < map_config->height)
	{
		print_str(map_config->map[i]);
		print_str("\n");
		i++;
	}
	print_str("------------------\n");
}


/*
** =============================================================================
** MAIN
** =============================================================================
*/

int	main(int argc, char **argv)
{
	t_map_config	map_config;
	int				fd;

	if (argc != 2)
	{
		print_str("Usage: ./cub3d <map.cub>\n");
		return (1);
	}
	if (!check_file(argv[1]))
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	map_config.map = NULL;
	map_config.height = 0;
	map_config.no = NULL;
	map_config.so = NULL;
	map_config.we = NULL;
	map_config.ea = NULL;

	if (!check_map(fd, &map_config))
	{
		print_str("Error: Invalid map configuration.\n");
		// Add cleanup function for allocated memory here
		close(fd);
		return (1);
	}
	print_str("Map configuration seems OK.\n");
	print_map(&map_config);
	if (!check_mini_map(&map_config))
	{
		print_str("Error: Mini-map is not valid (not closed or invalid chars).\n");
		// Add cleanup function for allocated memory here
		close(fd);
		return (1);
	}
	print_str("Mini-map validation passed.\n");
	close(fd);
	// Add cleanup function for all allocated memory here before exiting
	return (0);
}


