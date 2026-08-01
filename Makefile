NAME:=ft_ls
CC:=clang
CFLAGS:=-Wall -Wextra -Werror
SRC:=main.c opt.c files.c
SRC:=$(addprefix src/, $(SRC))
OBJ:=$(SRC:.c=.o)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

all: $(NAME)

re: fclean all

.PHONY: re all fclean clean
