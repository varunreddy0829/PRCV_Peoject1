# Makefile for OpenCV projects
# Sushma Ramesh

CC = g++
CFLAGS = -std=c++17 -I/opt/homebrew/include/opencv4
LDFLAGS = -L/opt/homebrew/lib -lopencv_core -lopencv_highgui -lopencv_videoio -lopencv_imgcodecs -lopencv_imgproc

# Targets
all: imgDisplay vidDisplay testBlur

imgDisplay: imgDisplay.cpp
	$(CC) $(CFLAGS) -o imgDisplay imgDisplay.cpp $(LDFLAGS)

vidDisplay: vidDisplay.cpp filters.o
	$(CC) $(CFLAGS) -o vidDisplay vidDisplay.cpp filters.o $(LDFLAGS)

testBlur: testBlur.cpp filters.o
	$(CC) $(CFLAGS) -o testBlur testBlur.cpp filters.o $(LDFLAGS)

filters.o: filters.cpp filters.h
	$(CC) $(CFLAGS) -c filters.cpp

clean:
	rm -f imgDisplay vidDisplay testBlur filters.o capture_*.png cathedral_blur*.png

.PHONY: all clean