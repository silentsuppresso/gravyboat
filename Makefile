CXX      := g++
CXXFLAGS := -std=c++20 -O3 -march=native -Wall -Wextra -Iinclude -MMD -MP
TEST_FLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g -Iinclude

TARGET   := engine
SRCS     := $(wildcard src/*.cpp)
OBJS     := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test:
	@mkdir -p build
	$(CXX) $(TEST_FLAGS) tests/test_position.cpp src/position.cpp -o build/test_position
	$(CXX) $(TEST_FLAGS) tests/test_attacks.cpp -o build/test_attacks
	./build/test_position
	./build/test_attacks

clean:
	rm -f $(OBJS) $(OBJS:.o=.d) $(TARGET)
	rm -rf build

.PHONY: all run test clean

-include $(OBJS:.o=.d)
