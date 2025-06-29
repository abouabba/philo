CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror #-g3 -fsanitize=thread
NAME	=	philo_bonus
SRC		=	cleanup_bonus.c init_bonus.c main_bonus.c \
			philo_rotine_bonus.c utils_bonus.c
OBJ		=	$(SRC:.c=.o)
HEADER	=	philo_bonus.h

all :$(NAME)

$(NAME) : $(OBJ)
	$(CC) $(CFLAGS)  $(OBJ) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean :clean   
	rm -f $(NAME)

re : fclean all
