NAME = philosopher
CC = cc 
CFLAG = -Wall -Werror -Wextra

SRCS =	behaviour.c dining.c exit_handle.c init.c parse.c philo.c \
		safe_check.c setter_getter.c timestamp.c 

OBJS =	$(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAG) -o $(NAME) $(OBJS) 

%.o: %.c philo.h
	$(CC) $(CFLAG) -c $< -o $@

clean:
		rm -rf $(OBJS)

fclean: clean
		rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
