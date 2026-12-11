CC = gcc
CFLAGS = -Wall -Wextra -Werror -I./include -g

TARGET = CrashTech
BUILD_DIR = build

SRCS = main.c $(wildcard src/*.c)
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

$(BUILD_DIR)/%.o: %.c $(DEPS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
	rm -f *.o src/*.o

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re