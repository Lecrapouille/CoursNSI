CXX      ?= g++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -pthread
SRCS     := $(wildcard *.cpp)
BINS     := $(SRCS:.cpp=)

all: $(BINS)

06_lock_free: 06_lock_free.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ -latomic

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# Version ThreadSanitizer d'un exemple : make tsan EX=01_data_race   (arguments : ARGS=seq)
tsan:
	$(CXX) -std=c++20 -g -O1 -pthread -fsanitize=thread $(EX).cpp -o $(EX)_tsan && ./$(EX)_tsan $(ARGS)

clean:
	rm -f $(BINS) *_tsan

.PHONY: all clean tsan
