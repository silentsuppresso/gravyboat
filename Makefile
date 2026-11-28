CXX      := g++
CXXFLAGS := -std=c++20 -O3 -march=native -Wall -Wextra -Iinclude -MMD -MP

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

clean:
	rm -f $(OBJS) $(OBJS:.o=.d) $(TARGET)

.PHONY: all run clean
-include $(OBJS:.o=.d)
