CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror #-g3 -fsanitize=leak
NAME	=	philo
SRC		=	init.c monitor.c philo.c routine.c utils.c
OBJ		=	$(SRC:.c=.o)
HEADER	=	philo.h

all :$(NAME)

$(NAME) : $(OBJ)
	$(CC) $(CFLAGS)  $(OBJ) -o $(NAME)

%.o: %.c  $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean :clean   
	rm -f $(NAME)

re : fclean all

.PHONY: clean