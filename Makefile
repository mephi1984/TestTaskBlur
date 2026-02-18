CXX = g++
CXXFLAGS = -Wall -O3
LDFLAGS = -lz

TARGET = blur
SRC = blur.cpp main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) output.png

