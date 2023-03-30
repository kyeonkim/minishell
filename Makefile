NAME = minishell
LIBFT = ./src/libft/libft.a
CC = gcc
CFLAGS = -g -Wall -Wextra -Werror #-fsanitize=address
LIBFT_DIR = ./src/libft
SRCS = minishell.c $(wildcard src/parse/list/*.c) $(wildcard src/*.c) $(wildcard src/built_in/*.c)\
	   $(wildcard src/excute/*.c) $(wildcard src/gnl/*.c) $(wildcard src/parse/*.c) test_utils.c

OBJS = $(SRCS:.c=.o)

$(NAME) : $(LIBFT) $(OBJS)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT) -lreadline -L /opt/homebrew/Cellar/readline/8.1.2/lib -L ~/.brew/opt/readline/lib

$(LIBFT) :
	make -C $(LIBFT_DIR) bonus

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ -I /opt/homebrew/Cellar/readline/8.1.2/include -I ./include -I ~/.brew/opt/readline/include

all: $(NAME)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re