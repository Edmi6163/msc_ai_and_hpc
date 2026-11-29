CXX      = g++
CXXFLAGS = -O3 -std=c++17 -Wall -Wextra -pthread
TARGET   = mandelbrot
SRC      = mandelbrot.cpp

# Default run arguments (override on CLI, e.g., `make run MODE=cyclic`)
WIDTH    ?= 4096
HEIGHT   ?= 4096
MAX_ITER ?= 1000
MODE     ?= block
THREADS  ?= 4

# Core layouts for your dijkstra node
P_CORES     ?= 0,2,4,6
E_CORES     ?= 16,17,18,19
MIXED_CORES ?= 0,2,16,17

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) $(WIDTH) $(HEIGHT) $(MAX_ITER) $(MODE) $(THREADS)

run-p: $(TARGET)
	taskset -c $(P_CORES) ./$(TARGET) $(WIDTH) $(HEIGHT) $(MAX_ITER) $(MODE) $(THREADS)

run-e: $(TARGET)
	taskset -c $(E_CORES) ./$(TARGET) $(WIDTH) $(HEIGHT) $(MAX_ITER) $(MODE) $(THREADS)

run-mixed: $(TARGET)
	taskset -c $(MIXED_CORES) ./$(TARGET) $(WIDTH) $(HEIGHT) $(MAX_ITER) $(MODE) $(THREADS)

clean:
	rm -f $(TARGET)

.PHONY: all run run-p run-e run-mixed clean