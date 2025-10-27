# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Target executable
TARGET = matrix_ops
SRC = matrix_ops.cpp

# Default rule
all: $(TARGET)

# Build target
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# Cross-platform clean
clean:
ifeq ($(OS),Windows_NT)
	-del /f $(TARGET).exe
else
	-rm -f $(TARGET)
endif
