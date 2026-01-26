# Makefile for OpenCV projects with custom effects
# Sushma Ramesh

CC = g++
CFLAGS = -std=c++17 `pkg-config --cflags opencv4`
LDFLAGS = `pkg-config --libs opencv4`

all: vidDisplay

vidDisplay: vidDisplay.cpp filters.cpp customEffects.cpp
	$(CC) $(CFLAGS) -o vidDisplay vidDisplay.cpp filters.cpp customEffects.cpp $(LDFLAGS)

clean:
	rm -f vidDisplay *.o capture_*.png

.PHONY: all clean