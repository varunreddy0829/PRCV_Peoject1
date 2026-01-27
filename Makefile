# Makefile for OpenCV + ONNX Runtime projects
# Linux Environment

CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 `pkg-config --cflags opencv4` -I/opt/onnxruntime/include

# Linker flags
# rpath avoids needing LD_LIBRARY_PATH
LDFLAGS = `pkg-config --libs opencv4` -lstdc++fs \
          -L/opt/onnxruntime/lib -Wl,-rpath,/opt/onnxruntime/lib -lonnxruntime

# Targets
all: imgDisplay vidDisplay da2-example da2-video

# -----------------------------
# Image Display
# -----------------------------
imgDisplay: imgDisplay.o
	$(CXX) $(CXXFLAGS) -o imgDisplay imgDisplay.o $(LDFLAGS)

imgDisplay.o: imgDisplay.cpp
	$(CXX) $(CXXFLAGS) -c imgDisplay.cpp

# -----------------------------
# Video Display (Main Project)
# -----------------------------
vidDisplay: vidDisplay.o filters.o utils.o faceDetect.o extensions.o customEffects.o
	$(CXX) $(CXXFLAGS) -o vidDisplay \
	vidDisplay.o filters.o utils.o faceDetect.o extensions.o customEffects.o \
	$(LDFLAGS)

vidDisplay.o: vidDisplay.cpp \
	filters.h utils.h faceDetect.h extensions.h customEffects.h DA2Network.hpp
	$(CXX) $(CXXFLAGS) -c vidDisplay.cpp

# -----------------------------
# Modules
# -----------------------------
filters.o: filters.cpp filters.h utils.h
	$(CXX) $(CXXFLAGS) -c filters.cpp

utils.o: utils.cpp utils.h
	$(CXX) $(CXXFLAGS) -c utils.cpp

faceDetect.o: faceDetect.cpp faceDetect.h
	$(CXX) $(CXXFLAGS) -c faceDetect.cpp

extensions.o: extensions.cpp extensions.h
	$(CXX) $(CXXFLAGS) -c extensions.cpp

customEffects.o: customEffects.cpp customEffects.h
	$(CXX) $(CXXFLAGS) -c customEffects.cpp

# -----------------------------
# Depth Anything Examples
# -----------------------------
da2-example: da2-example.o
	$(CXX) $(CXXFLAGS) -o da2-example da2-example.o $(LDFLAGS)

da2-example.o: da2-example.cpp DA2Network.hpp
	$(CXX) $(CXXFLAGS) -c da2-example.cpp

da2-video: da2-video.o
	$(CXX) $(CXXFLAGS) -o da2-video da2-video.o $(LDFLAGS)

da2-video.o: da2-video.cpp DA2Network.hpp
	$(CXX) $(CXXFLAGS) -c da2-video.cpp

# -----------------------------
# Cleanup
# -----------------------------
clean:
	rm -f *.o imgDisplay vidDisplay da2-example da2-video
