CXX = g++
CXXFLAGS = -Wall -O2
TARGET = hash_prog
LIBS = -lcryptopp

all: $(TARGET)

$(TARGET): $(TARGET).cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(TARGET).cpp $(LIBS)

clean:
	rm -f $(TARGET) *.o
