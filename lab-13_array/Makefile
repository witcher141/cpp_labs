.PHONY: all clean

CXX=g++
CXXFLAGS=-std=c++17 -Wall -Werror -Wextra
INCDIRS=-Iinclude
EXECUTABLE=lab-13_array

INCS=$(wildcard include/*.hpp include/*.h)
SRCS=src/main.cpp
OBJS=$(patsubst src/%.cpp, obj/%.o, $(SRCS))

all: $(EXECUTABLE)

obj:
	mkdir obj

obj/%.o: src/%.cpp $(INCS) | obj
	$(CXX) -c $(CXXFLAGS) $(INCDIRS) $< -o $@

$(EXECUTABLE): $(OBJS)
	$(CXX) $(OBJS) -o $(EXECUTABLE)

clean:
	rm -rf obj
	rm $(EXECUTABLE)
