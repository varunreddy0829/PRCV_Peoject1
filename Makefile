CXX = g++
CXXFLAGS = -std=c++17 `pkg-config --cflags opencv4`
LDFLAGS = `pkg-config --libs opencv4` -lstdc++fs

all: imgDisplay vidDisplay

imgDisplay: imgDisplay.cpp
	$(CXX) $(CXXFLAGS) -o imgDisplay imgDisplay.cpp $(LDFLAGS)

vidDisplay: vidDisplay.cpp
	$(CXX) $(CXXFLAGS) -o vidDisplay vidDisplay.cpp $(LDFLAGS)

clean:
	rm -f imgDisplay vidDisplay
