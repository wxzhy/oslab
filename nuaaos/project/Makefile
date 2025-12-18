# 为 project 目录下源文件编写 Makefile
# 要求使用变量
# 生成可执行文件 app
# 注意, 可执行文件名一定是 app

CC = gcc
CFLAGS = -Wall -g
SRCS = main.c max.c min.c
OBJS = $(SRCS:.c=.o)
TARGET = app

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
