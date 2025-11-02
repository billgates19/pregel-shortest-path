CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = pregel_shortest_path
SOURCES = main.cpp
HEADERS = vertex.h shortest_path_vertex.h pregel_runner.h

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Clean build artifacts
clean:
	rm -f $(TARGET) *.o

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

