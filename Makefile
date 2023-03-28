NAME = minishell
LIBFT = ./libft/libft.a
CC = gcc
CFLAGS = -g -Wall -Wextra -Werror -fcommon
LIBFT_DIR = libft
SRCS = minishell.c parse.c upd_split.c excute.c ./built_in/ft_echo.c ./built_in/ft_export.c \
		./built_in/ft_env.c ./built_in/ft_cd.c ./built_in/ft_exit.c ./built_in/ft_pwd.c \
		./built_in/ft_unset.c test_utils.c gnl/get_next_line.c gnl/get_next_line_utils.c \
		piscine_join.c piscine_split.c signal.c error.c

OBJS = $(SRCS:.c=.o)

$(NAME) : $(LIBFT) $(OBJS)
	cp $(LIBFT) ./$(NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT) -lreadline -L /opt/homebrew/Cellar/readline/8.1.2/lib 

$(LIBFT) :
	make -C $(LIBFT_DIR) bonus

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ -I /opt/homebrew/Cellar/readline/8.1.2/include -I .

all: $(NAME)

clean:
	make -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re