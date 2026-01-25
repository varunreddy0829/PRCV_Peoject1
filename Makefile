# Makefile for OpenCV projects
# Sushma Ramesh

CC = g++
CFLAGS = -std=c++17 -I/opt/homebrew/include/opencv4 -I/opt/homebrew/include -I/usr/local/onnxruntime/include -I/usr/local/onnxruntime/include/onnxruntime
LDFLAGS = -L/opt/homebrew/lib -L/usr/local/onnxruntime/lib -lopencv_core -lopencv_highgui -lopencv_videoio -lopencv_imgcodecs -lopencv_imgproc -lonnxruntime

# Targets
all: imgDisplay vidDisplay testBlur da2-example da2-video

imgDisplay: imgDisplay.cpp
	$(CC) $(CFLAGS) -o imgDisplay imgDisplay.cpp $(LDFLAGS)

vidDisplay: vidDisplay.cpp filters.o
	$(CC) $(CFLAGS) -o vidDisplay vidDisplay.cpp filters.o $(LDFLAGS)

testBlur: testBlur.cpp filters.o
	$(CC) $(CFLAGS) -o testBlur testBlur.cpp filters.o $(LDFLAGS)

da2-example: da2-example.cpp DA2Network.hpp
	$(CC) $(CFLAGS) -o da2-example da2-example.cpp $(LDFLAGS)

da2-video: da2-video.cpp DA2Network.hpp
	$(CC) $(CFLAGS) -o da2-video da2-video.cpp $(LDFLAGS)

filters.o: filters.cpp filters.h
	$(CC) $(CFLAGS) -c filters.cpp

clean:
	rm -f imgDisplay vidDisplay testBlur da2-example da2-video filters.o capture_*.png cathedral_blur*.png depth_*.png

.PHONY: all clean