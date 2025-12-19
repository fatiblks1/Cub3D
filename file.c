

#include "../cub3d.h"



t_texture *get_wall_texture(t_data *data,int x,int *tex_x)
{
	t_texture *tex;

	if(data->rays[x].side == 'N')
		tex = &data->tex_no;
	else if(data->rays[x].side == 'S')
		tex = &data->tex_so;
	else if(data->rays[x].side == 'E')
		tex = &data->tex_ea;
	else
		tex = &data->tex_we;
	*tex_x = (int)(data->rays[x].wall_x * tex->width);
	if(*tex_x < 0)
		*tex_x = 0;
	if(*tex_x >= tex->width)
		*tex_x = tex->width - 1;
	return(tex);
}


void draw_wall_column(t_data *data, int x,t_texture *tex, int tex_x)
{
	int y;
	double step;
	double tex_pos;
	int tex_y;
	unsigned int *tp;

	step = (double)tex->height / data->wall_height;
	
}