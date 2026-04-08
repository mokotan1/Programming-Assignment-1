CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0

SRCDIR = src

SOURCES = \
	$(SRCDIR)/main.cpp \
	$(SRCDIR)/input_gen.cpp \
	$(SRCDIR)/quick_sort.cpp \
	$(SRCDIR)/merge_sort.cpp \
	$(SRCDIR)/heap_sort.cpp \
	$(SRCDIR)/counting_sort.cpp \
	$(SRCDIR)/radix_sort.cpp

OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean

all: sort_benchmark

sort_benchmark: $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS)

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	$(RM) sort_benchmark $(OBJECTS)
