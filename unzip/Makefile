CC		:= clang
INCLUDE	:= -I./include
CFLAGS	:= -W -Wall -Wextra

NAME	:= my_unzip
SRC		:= src/main.c	\
		src/alg/cpio.c
OBJ		:= $(SRC:.c=.o)

ifeq ($(DEBUG), 1)
	CFLAGS	+= -g3 -fsanitize=address
endif

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

.PHONY: all clean fclean re
