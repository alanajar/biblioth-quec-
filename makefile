EXEC = app

SRC =  $(wildcard src/*.cpp)

OBJ = $(SRC:.cpp=.o)

CPP = g++

FLAG = -Wall

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CPP) -o $@ $^

%.o: %.cpp
	$(CPP) $(FLAG) -c $< -o $@
