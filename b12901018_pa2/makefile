# ==========================
# NTU Algorithms - PA2
# Makefile for Maximum Planar Subset
# This Makefile is mostly assisted by ChatGPT5
# ==========================

CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall

SRC = src/main.cpp
BIN_DIR = bin
TARGET = $(BIN_DIR)/mps

# Default rule
all: $(TARGET)

# Compile rule
$(TARGET): $(SRC)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Clean rule
clean:
	rm -f $(TARGET)
