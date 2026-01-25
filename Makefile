# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 `pkg-config --cflags opencv4`
LDFLAGS = `pkg-config --libs opencv4`

# Targets
all: imgDisplay vidDisplay testBlur customEffects

# Image display program
imgDisplay: imgDisplay.cpp filters.cpp
	$(CXX) $(CXXFLAGS) imgDisplay.cpp filters.cpp -o imgDisplay $(LDFLAGS)

# Video display program
vidDisplay: vidDisplay.cpp filters.cpp
	$(CXX) $(CXXFLAGS) vidDisplay.cpp filters.cpp -o vidDisplay $(LDFLAGS)

# Test blur program
testBlur: testBlur.cpp filters.cpp
	$(CXX) $(CXXFLAGS) testBlur.cpp filters.cpp -o testBlur $(LDFLAGS)

# Custom effects for Task 12
customEffects: customEffects_test.cpp customEffects.cpp
	$(CXX) $(CXXFLAGS) customEffects_test.cpp customEffects.cpp -o customEffects $(LDFLAGS)

# Clean up compiled files
clean:
	rm -f imgDisplay vidDisplay testBlur customEffects *.o

.PHONY: all clean