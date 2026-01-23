CXX = g++
CXXFLAGS = -std=c++17 `pkg-config --cflags opencv4`
LDFLAGS = `pkg-config --libs opencv4` -lstdc++fs

all: imgDisplay vidDisplay

imgDisplay: imgDisplay.o
	$(CXX) $(CXXFLAGS) -o imgDisplay imgDisplay.o $(LDFLAGS)

imgDisplay.o: imgDisplay.cpp
	$(CXX) $(CXXFLAGS) -c imgDisplay.cpp

vidDisplay: vidDisplay.o filter.o
	$(CXX) $(CXXFLAGS) -o vidDisplay vidDisplay.o filter.o $(LDFLAGS)

vidDisplay.o: vidDisplay.cpp filter.h
	$(CXX) $(CXXFLAGS) -c vidDisplay.cpp

filter.o: filter.cpp filter.h
	$(CXX) $(CXXFLAGS) -c filter.cpp

clean:
	rm -f *.o imgDisplay vidDisplay
