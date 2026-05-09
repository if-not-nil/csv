CXX = c++
CXXFLAGS = -std=c++23 -Wall -Isrc -include src/prelude.hpp
SRCDIR = src

out: example.cpp $(SRCDIR)/*.cpp
	$(CXX) $(CXXFLAGS) -o $@ example.cpp $(SRCDIR)/*.cpp

example: out
	cat ./data.csv | ./out

clean:
	rm -f csv_processor
