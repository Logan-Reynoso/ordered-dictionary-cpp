CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic

.PHONY: all test clean
all: words
words: words.cpp Dictionary.hpp
	$(CXX) $(CXXFLAGS) words.cpp $(LDFLAGS) -o $@
tree-test: test.cpp Dictionary.hpp
	$(CXX) $(CXXFLAGS) test.cpp $(LDFLAGS) -o $@
test: all tree-test
	./tree-test
	printf 'Blue slug blue\n' | ./words | grep -q 'blue'
	printf 'Blue slug blue\n' | ./words --unique | diff -u - expected.txt
clean:
	rm -f words tree-test
