CC = g++
CFLAGS = -std=c++17 -O2 -Wall
SRC = main.cpp population.cpp person.cpp
EXEC = test2

all: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(EXEC)

clean:
	rm -f $(EXEC)
	
.PHONY: all clean