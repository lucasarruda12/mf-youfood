B_SRCS := $(wildcard lang/c/*.c)

build:
	gcc -Wall -Wextra -I./lang/c ui/main.c \
		$(B_SRCS) -o youfood -lncurses