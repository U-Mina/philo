NAME = philo
CC = cc 
CFLAG = -Wall -Werror -Wextra

SRCS =	behaviour.c create_utils.c init.c input_exit.c \
		monitor.c philo.c setter_getter.c time.c 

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
