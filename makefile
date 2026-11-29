CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++20 -g
TARGET   = lef
SRCS = src/main.cpp src/Runner.cpp
OBJS = $(SRCS:.cpp=.o)

ifeq ($(OS),Windows_NT)
OUTPUT = $(TARGET).exe
else
OUTPUT = $(TARGET)
endif

all: $(OUTPUT)

$(OUTPUT): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(OUTPUT) $(OBJS)

run: $(OUTPUT)
	./$(OUTPUT)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: all clean run
clean:
	rm -f $(OBJS) $(OUTPUT)
