TEST = SHA256
TARGET = SHA256.a
INCLUDE = include
TESTOBJS = crypto/SHA256.o main/main.o utils/input.o
OBJS = crypto/SHA256.o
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

