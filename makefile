# Compiler
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

# Target executable name
TARGET = matrix_ops

# Source files
SOURCES = lab9.cpp

# Object files 
OBJECTS = $(SOURCES:.cpp=.o)

# Default target - builds the program
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up generated files
clean:
	rm -f $(OBJECTS) $(TARGET)
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run