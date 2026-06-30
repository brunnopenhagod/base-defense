CXX = g++
FLAGS = -std=c++17 -Iinclude
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

base-defense: $(OBJ)
	$(CXX) $(OBJ) -o base-defense $(LIBS)

src/%.o: src/%.cpp
	$(CXX) $(FLAGS) -c $< -o $@

clean:
	rm -f src/*.o base-defense
