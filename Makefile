CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = lab6
SOURCES = main.cpp scheduling.cpp

all: $(TARGET)

$(TARGET): $(SOURCES) scheduling.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)