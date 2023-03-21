NAME = minishell
LIBFT = ./libft/libft.a
CC = gcc
CFLAGS = -g -Wall -Wextra -Werror -fcommon
LIBFT_DIR = libft
SRCS = minishell.c parse.c ft_split.c excute.c ./built_in/echo.c ./built_in/export.c \
		./built_in/env.c ./built_in/cd.c ./built_in/exit.c ./built_in/pwd.c \
		./built_in/unset.c test_utils.c gnl/get_next_line.c gnl/get_next_line_utils.c \
		piscine_join.c piscine_split.c

OBJS = $(SRCS:.c=.o)

$(NAME) : $(LIBFT) $(OBJS)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT) -lreadline

$(LIBFT) :
	make -C $(LIBFT_DIR) all

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ -I.

all: $(NAME)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re