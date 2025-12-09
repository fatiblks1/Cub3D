CC = cc 
CFLAGS = -Wall -Werror -Wextra -fsanitize=address
# MLX42 = /mnt/homes/nrais/Desktop/MLX42
MLX_FLAGS = -lmlx -framework OpenGL -framework AppKit 


NAME = cub3D 
HEADER = cub3d.h 

SRCS = cub3d.c parsing/check_file.c parsing/check_map.c parsing/check_mini_map.c utils/ft_split.c utils/gc.c utils/gnl.c utils/libft_utils.c utils/utils1.c utils/utils2.c raycast/main.c raycast/movemets.c  raycast/map.c raycast/init.c raycast/walls.c raycast/textures.c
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
