# ==========================
# NTU Algorithms - PA3-2
# Makefile for Routing Project
# ==========================

CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall

SRC_DIR = src
SRC = $(wildcard $(SRC_DIR)/*.cpp)

BIN_DIR = bin
TARGET = $(BIN_DIR)/router

# Default rule
all: $(TARGET)

# Compile rule
$(TARGET): $(SRC)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)


# Clean rule
clean:
	rm -f $(TARGET)
