CC = cc 
CFLAGS = -Wall -Werror -Wextra -fsanitize=address


NAME = cub3D 
HEADER = cub3d.h 

SRCS = cub3d.c parsing/check_file.c parsing/check_map.c parsing/check_mini_map.c utils/ft_split.c \
		utils/gc.c utils/gnl.c utils/libft_utils.c utils/utils1.c utils/utils2.c
OBJS = $(SRCS:.c=.o)

all:$(NAME)

$(NAME):$(OBJS)
	$(CC) $(CFLAGS) $(OBJS)  -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re:fclean all
