CC = cc 
CFLAGS = -Wall -Werror -Wextra 
MLX_FLAGS = -lmlx -framework OpenGL -framework AppKit 


NAME = cub3D 
HEADER = cub3d.h 

SRCS = cub3d.c parsing/check_file.c parsing/check_map.c parsing/check_map1.c parsing/check_mini_map.c utils/ft_split.c utils/gc.c utils/get_next_line.c utils/get_next_line_utils.c utils/libft_utils.c utils/utils1.c utils/utils2.c utils/utils3.c raycast/raycast.c raycast/frame.c raycast/movemets.c raycast/utils.c raycast/dda.c raycast/init.c raycast/walls.c raycast/textures.c
OBJS = $(SRCS:.c=.o)

all:$(NAME)

$(NAME):$(OBJS)
	$(CC) $(CFLAGS) $(MLX_FLAGS) $(OBJS)  -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -Imlx -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re:fclean all