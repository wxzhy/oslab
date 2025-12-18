# 自己实现
# 要求可执行程序名是 sh

CC = gcc
CFLAGS = -Wall -g
SRCS = main.c cmd.c parse.c
OBJS = $(SRCS:.c=.o)
TARGET = sh

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
