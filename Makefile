CC = gcc
CFLAGS = -Wall -Wextra -Werror -I./include -g

TARGET = CrashTech

SRCS = main.c $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)
DEPS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re
