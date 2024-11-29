NAME = philosophers
CC = cc 
CFLAG = -Wall -Werror -Wextra

SRCDIR = philo
LIBFTDIR = libft

SRCS = $(SRCDIR)/philo.c 
LIBFT = $(LIBFTDIR)/libft.a 

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
		make -sC $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGES) $(OBJS) $(LIBFT) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAG) -c $< -o $@

clean:
		rm -rf $(OBJ)
		make clean -C $(LIBFT_DIR)

fclean: clean
		rm -rf $(NAME)
		make fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all clean fclean re
