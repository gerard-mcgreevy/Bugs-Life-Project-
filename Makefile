# Makefile for Bug Board project
# Usage:
#   make        → compile everything into an executable called 'bugboard'
#   make clean  → delete the compiled files

# The compiler and flags to use
CXX      = g++
CXXFLAGS = -std=c++17 -Wall

# Name of the final program
TARGET = bugboard

# All the .cpp source files in the project
SOURCES = main.cpp Bug.cpp Crawler.cpp Hopper.cpp Board.cpp

# Object files (one .o per .cpp, generated automatically)
OBJECTS = $(SOURCES:.cpp=.o)

# Default rule: build the program
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Rule: compile each .cpp into a .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule: remove compiled files
clean:
	rm -f $(OBJECTS) $(TARGET)
