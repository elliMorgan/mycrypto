OBJS=src/main.o src/nyx.o src/galois.o
TARGET=nyx
INCLUDE=include
CFLAGS=-I$(INCLUDE) -Werror -Wall -Wextra -Wpedantic


all: fullclean $(TARGET) clean


$(TARGET): $(OBJS)
	gcc -o $(TARGET) $(CFLAGS) $(OBJS)


%.o: %.c
	gcc -c $(CFLAGS) -o $@ $<


clean:
	-rm $(OBJS)


fullclean: clean
	-rm $(TARGET)

