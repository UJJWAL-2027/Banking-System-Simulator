CXX=g++
CXXFLAGS=-std=c++17 -O2 -Wall
SRC=$(wildcard src/*.cpp)
OBJ=$(SRC:.cpp=.o)
TARGET=banking
TESTSRC=$(wildcard tests/*.cpp)

all: $(TARGET)
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(TARGET)
run: $(TARGET)
	./$(TARGET)
test:
	$(CXX) $(CXXFLAGS) $(SRC) $(TESTSRC) -o test && ./test
clean:
	rm -f $(OBJ) $(TARGET) test *.o users.csv accounts.csv transactions.log
