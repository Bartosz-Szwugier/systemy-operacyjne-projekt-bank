CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
PROGRAMY = dyrektor rejestracja pracownik klient

all: $(PROGRAMY)

$(PROGRAMY): %: %.cpp wspolne.hpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(PROGRAMY)

.PHONY: all clean
