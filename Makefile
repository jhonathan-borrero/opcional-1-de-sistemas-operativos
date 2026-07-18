CXX = g++
CXXFLAGS = -std=c++17 -Iinclude -Wall -Wextra 
SRC = main.cpp \
    src/core/MLQEngine.cpp \
    src/core/Proceso.cpp \
    src/io/InputReader.cpp \
    src/io/OutputWriter.cpp \
    src/schedulers/RoundRobinScheduler.cpp \
    src/schedulers/SJFScheduler.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = opcional1

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
