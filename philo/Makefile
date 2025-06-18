NAME    = philo
CC      = cc
CFLAGS  = -Wall -Wextra -Werror # -fsanitize=thread -g3

SRCS    = philo.c init.c routine.c utils.c monitor.c
OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
