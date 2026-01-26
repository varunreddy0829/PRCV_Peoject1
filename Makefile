# Makefile for OpenCV projects
# Sushma Ramesh

CC = g++
CFLAGS = -std=c++17 -I/opt/homebrew/include/opencv4
LDFLAGS = -L/opt/homebrew/lib -lopencv_core -lopencv_highgui -lopencv_videoio -lopencv_imgcodecs -lopencv_imgproc

# Targets
all: imgDisplay vidDisplay

imgDisplay: imgDisplay.cpp
	$(CC) $(CFLAGS) -o imgDisplay imgDisplay.cpp $(LDFLAGS)

vidDisplay: vidDisplay.cpp filters.o
	$(CC) $(CFLAGS) -o vidDisplay vidDisplay.cpp filters.o $(LDFLAGS)

filters.o: filters.cpp filters.h
	$(CC) $(CFLAGS) -c filters.cpp
blurTest: blurTest.cpp filters.o
	$(CC) $(CFLAGS) -o blurTest blurTest.cpp filters.o $(LDFLAGS)
clean:
	rm -f imgDisplay vidDisplay filters.o capture_*.png
.PHONY: all clean