CXX = g++
CXXFLAGS = -std=c++23 -Wall -Iinclude
LDFLAGS = -lws2_32

SOURCES = $(wildcard src/*.cpp src/**/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)

winsmpp: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o winsmpp $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	if exist winsmpp.exe del winsmpp.exe
	if exist src\*.o del src\*.o

.PHONY: clean
