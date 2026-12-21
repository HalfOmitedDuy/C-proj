CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = pgm_tool

SRCS = main.c pgm_io.c pixel_ops.c geo_ops.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c image.h
	$(CC) $(CFLAGS) -c $< -o $@

asan: CFLAGS += -fsanitize=address
asan: clean $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)