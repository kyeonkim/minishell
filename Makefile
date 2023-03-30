NAME = minishell
LIBFT = ./src/libft/libft.a
CC = gcc
CFLAGS = -g -Wall -Wextra -Werror -fsanitize=address
LIBFT_DIR = ./src/libft
SRCS = minishell.c $(wildcard src/parse/list/*.c) $(wildcard src/*.c) $(wildcard src/built_in/*.c)\
	   $(wildcard src/excute/*.c) $(wildcard src/gnl/*.c) $(wildcard src/parse/*.c) test_utils.c

OBJS = $(SRCS:.c=.o)

$(NAME) : $(LIBFT) $(OBJS)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT) -lreadline -L /Users/daewoole/.brew/Cellar/readline/8.2.1/lib 

$(LIBFT) :
	make -C $(LIBFT_DIR) bonus

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ -I /Users/daewoole/.brew/Cellar/readline/8.2.1/include -I ./include

# /opt/homebrew/Cellar/readline/8.1.2/include

all: $(NAME)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re