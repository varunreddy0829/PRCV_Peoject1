# Makefile for OpenCV + ONNX Runtime projects
# Adapted for Linux Environment

CXX = g++
# Include OpenCV headers via pkg-config and ONNX Runtime headers explicitly
CXXFLAGS = -std=c++17 `pkg-config --cflags opencv4` -I/opt/onnxruntime/include

# Link OpenCV libs via pkg-config, Standard C++ FS, and ONNX Runtime
# -Wl,-rpath sets the runtime library search path so you don't need to set LD_LIBRARY_PATH manually
LDFLAGS = `pkg-config --libs opencv4` -lstdc++fs \
          -L/opt/onnxruntime/lib -Wl,-rpath,/opt/onnxruntime/lib -lonnxruntime

# Targets
all: imgDisplay vidDisplay da2-example da2-video

# --- Image Display ---
imgDisplay: imgDisplay.o
	$(CXX) $(CXXFLAGS) -o imgDisplay imgDisplay.o $(LDFLAGS)

imgDisplay.o: imgDisplay.cpp
	$(CXX) $(CXXFLAGS) -c imgDisplay.cpp

# --- Video Display (Main Project) ---
# Links all modules: Main, Filters, Utils, FaceDetect, Extensions
vidDisplay: vidDisplay.o filter.o utils.o faceDetect.o extensions.o
	$(CXX) $(CXXFLAGS) -o vidDisplay vidDisplay.o filter.o utils.o faceDetect.o extensions.o $(LDFLAGS)

vidDisplay.o: vidDisplay.cpp filter.h faceDetect.h utils.h extensions.h DA2Network.hpp
	$(CXX) $(CXXFLAGS) -c vidDisplay.cpp

# --- Modules ---
filter.o: filter.cpp filter.h utils.h
	$(CXX) $(CXXFLAGS) -c filter.cpp

utils.o: utils.cpp utils.h
	$(CXX) $(CXXFLAGS) -c utils.cpp

faceDetect.o: faceDetect.cpp faceDetect.h
	$(CXX) $(CXXFLAGS) -c faceDetect.cpp

extensions.o: extensions.cpp extensions.h
	$(CXX) $(CXXFLAGS) -c extensions.cpp

# --- Depth Anything Examples ---
da2-example: da2-example.o
	$(CXX) $(CXXFLAGS) -o da2-example da2-example.o $(LDFLAGS)

da2-example.o: da2-example.cpp DA2Network.hpp
	$(CXX) $(CXXFLAGS) -c da2-example.cpp

da2-video: da2-video.o
	$(CXX) $(CXXFLAGS) -o da2-video da2-video.o $(LDFLAGS)

da2-video.o: da2-video.cpp DA2Network.hpp
	$(CXX) $(CXXFLAGS) -c da2-video.cpp

# --- Cleanup ---
clean:
	rm -f *.o imgDisplay vidDisplay da2-example da2-video
