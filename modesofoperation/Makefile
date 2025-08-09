INCLUDE=../include
OBJS=src/cbc.o src/lbc.o
CC=gcc
AR=ar
ARFLAGS=rcs
TARGET=libmodesofoperation.a
CFLAGS=-Wall -Wextra -Werror -Wpedantic -I$(INCLUDE)

.SILENT:

all: fullclean $(TARGET) clean


$(TARGET): $(OBJS)
	@echo Building $(TARGET) with $(OBJS)
	$(AR) $(ARFLAGS) $(TARGET) $(OBJS)


%.o: %.c
	@echo Compiling $@
	$(CC) -c $(CFLAGS) -o $@ $<


clean:
	@echo Removing $(OBJS)
	-rm $(OBJS)


fullclean: clean
	@echo Removing $(TARGET)
	-rm $(TARGET)

