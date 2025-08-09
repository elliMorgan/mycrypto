OBJS=src/nyx.o src/galois.o
AR=ar
ARFLAGS=rcs
TARGET=libnyx.a
TESTOBJS=src/main.o
TEST=test
INCLUDE=../include
CFLAGS=-I$(INCLUDE) -Werror -Wall -Wextra -Wpedantic


.SILENT:
all: fullclean $(TARGET) clean


$(TEST): CFLAGS += -DDEBUG
$(TEST): CFLAGS += -DTEST
$(TEST): $(TESTOBJS)
$(TEST): debug
	echo Building $(TEST) $(CFLAGS)
	gcc $(CFLAGS) -o $(TEST) $(TESTOBJS) -L. -lnyx
	strip --strip-all $(TEST)


$(TARGET): $(OBJS)
# 	gcc -o $(TARGET) $(CFLAGS) $(OBJS)
# 	strip --strip-all $(TARGET)
	echo Building $(TARGET) from $(OBJS)
	$(AR) $(ARFLAGS) $(TARGET) $(OBJS)


debug: CFLAGS += -DDEBUG
debug: fullclean $(TARGET) clean


%.o: %.c
	echo Compiling $@ from $<
	gcc -c $(CFLAGS) -o $@ $<


clean:
	echo Removing $(TESTOBJS) $(OBJS)
	-rm $(TESTOBJS)
	-rm $(OBJS)


fullclean: clean
	echo Removing $(TEST) $(TARGET)
	-rm $(TEST)
	-rm $(TARGET)

