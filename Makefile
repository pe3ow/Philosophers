NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread -g3
RM = rm -f

SRCS = main.c utils.c utils2.c init.c
OBJS = $(SRCS:.c=.o)

LIBFT = Libft/libft.a
PRINTF = ft_printf/libftprintf.a
INCLUDES = -I ./Libft -I ./ft_printf -I .

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(PRINTF) -o $(NAME)

%.o: %.c philosophers.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C Libft

$(PRINTF):
	make -C ft_printf

clean:
	$(RM) $(OBJS)
	make clean -C Libft
	make clean -C ft_printf

fclean: clean
	$(RM) $(NAME)
	make fclean -C Libft
	make fclean -C ft_printf

re: fclean all

.PHONY: all clean fclean re
