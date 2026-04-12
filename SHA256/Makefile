TEST = SHA256
TARGET = SHA256.a
INCLUDE = ../include
OBJS = src/SHA256.o
TESTOBJS = $(OBJS) src/main.o
C = gcc
CXX = g++


all: clean $(TEST) $(TARGET)


$(TARGET): $(OBJS)
	$(AR) rcs $(TARGET) $(OBJS)


$(TEST): $(TESTOBJS)
	$(CXX) -m32 -Wall -Wextra -o $(TEST) $(TESTOBJS)
	-strip --strip-all $(TEST)


%.o: %.cpp
	$(CXX) -m32 -c -o $@ $< -I $(INCLUDE)


clean:
	-rm -rf $(TESTOBJS)

