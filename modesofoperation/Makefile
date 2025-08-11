OBJS=src/cbc.o src/lbc.o
AR=ar
ARFLAGS=rcs
TARGET=libmodesofoperation.a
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
	gmake -C ../nyx debug
	echo Building $(TEST) $(CFLAGS)
	gcc $(CFLAGS) -o $(TEST) $(TESTOBJS) -L. -lmodesofoperation -L../nyx -lnyx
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

