CXX = g++
CXXFLAGS = -std=c++17 `pkg-config --cflags opencv4`
LDFLAGS = `pkg-config --libs opencv4` -lstdc++fs

all: imgDisplay vidDisplay 

imgDisplay: imgDisplay.o
	$(CXX) $(CXXFLAGS) -o imgDisplay imgDisplay.o $(LDFLAGS)

imgDisplay.o: imgDisplay.cpp
	$(CXX) $(CXXFLAGS) -c imgDisplay.cpp

vidDisplay: vidDisplay.o filter.o utils.o faceDetect.o
	$(CXX) $(CXXFLAGS) -o vidDisplay vidDisplay.o filter.o utils.o faceDetect.o $(LDFLAGS)

vidDisplay.o: vidDisplay.cpp filter.h faceDetect.h utils.h
	$(CXX) $(CXXFLAGS) -c vidDisplay.cpp

filter.o: filter.cpp filter.h
	$(CXX) $(CXXFLAGS) -c filter.cpp

utils.o: utils.cpp utils.h
	$(CXX) $(CXXFLAGS) -c utils.cpp

faceDetect.o : faceDetect.cpp faceDetect.h
	$(CXX) $(CXXFLAGS) -c faceDetect.cpp

clean:
	rm -f *.o imgDisplay vidDisplay
