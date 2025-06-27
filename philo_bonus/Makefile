NAME = philo_bonus
CC = cc
CFLAGS = -Wall -Wextra -Werror -g3 -fsanitize=thread
SRC =	main_bonus.c philo_rotine_bonus.c utils_bonus.c \
		init_bonus.c cleanup_bonus.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
