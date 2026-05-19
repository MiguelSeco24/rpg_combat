CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
INCLUDES = -Iinclude
TARGET   = rpg_combat
SRC      = src/main.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) tests/test.txt

clean:
	rm -f $(TARGET)
