CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

TARGET = analyzeData
SRCS = analyzeData.cxx customFunctions.cxx
OBJS = $(SRCS:.cxx=.o)
HEADERS = customFunctions.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cxx $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
