

#include "../cub3d.h"



int pars_config_line(int *start_end,char *line,t_map_config *map_config)
{
	char *r;

	r = get_word(line);
	if (r[0] == '1' || r[0] == '0')
	{
		if (start_end[1])
			return (0);
		start_end[0] = 1;
		char *n=trimi_l9dam(line);
		if(!check_line(n))
			return(0);
		if (!handel_map(n, map_config))
			return (0);
	}
	else
	{
		char *new = trim_line(line);
		if (!new || !new[0])
		{
			if (start_end[0])
				start_end[1] = 1; // i have to trimm after the map and check after map
		}
		else if (start_end[1] || (new && new[0]))
			return (0);
	}
}


int pars_map_line(t_check *check, char *line, t_map_config *map_config,
		int *start_end)
{
	char	*path;
	char	*r;

	r = get_word(line);
	if (!r)
		return (0);
	if (!ft_strcmp(r, "NO") || !ft_strcmp(r, "SO") || !ft_strcmp(r, "EA")
		|| !ft_strcmp(r, "WE") || !ft_strcmp(r, "F") || !ft_strcmp(r, "C"))
	{
		if (start_end[0])
			return (0);
		path = get_path(line);
		path = get_path(line);

		if (!path || !handel_directions_colors(r, path, check, map_config))
			return (0);
	}
}




int	line_parser(t_check *check, char *line, t_map_config *map_config,
		int *start_end)
{
	char	*path;
	char	*r;

	r = get_word(line);
	if (!r)
		return (0);
	if (!ft_strcmp(r, "NO") || !ft_strcmp(r, "SO") || !ft_strcmp(r, "EA")
		|| !ft_strcmp(r, "WE") || !ft_strcmp(r, "F") || !ft_strcmp(r, "C"))
	{
		if (start_end[0])
			return (0);
		path = get_path(line);
		path = get_path(line);

		if (!path || !handel_directions_colors(r, path, check, map_config))
			return (0);
	}
	else if (r[0] == '1' || r[0] == '0')
	{
		if (start_end[1])
			return (0);
		start_end[0] = 1;
		char *n=trimi_l9dam(line);
		if(!check_line(n))
			return(0);
		if (!handel_map(n, map_config))
			return (0);
	}
	else
	{
		char *new = trim_line(line);
		if (!new || !new[0])
		{
			if (start_end[0])
				start_end[1] = 1; // i have to trimm after the map and check after map
		}
		else if (start_end[1] || (new && new[0]))
			return (0);
	}
	return (1);
}
