# Makefile for compiling a multi-file C++ program

# Compiler to use
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++20
LDLIBS = -lgflags

# Name of the executable to create
TARGET = main

SOURCES = main.cpp complex.cpp my_pair.cpp
# Object files (generated from the source files)
OBJECTS = $(SOURCES:.cpp=.o)

# Rule to link the object files into the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDLIBS) -o $@

# Rule to compile the source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Phony targets for cleaning up and running the program
.PHONY: clean run

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)