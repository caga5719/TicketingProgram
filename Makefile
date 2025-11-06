CXX = g++ 
FLAGS = -std=c++17 -Wall -Werror -Wpedantic

all: main

main: main.cpp EventManager.o Event.o User.o
	${CXX} ${FLAGS} main.cpp EventManager.o Event.o User.o -o main

EventManager.o: EventManager.cpp
	${CXX} ${FLAGS} EventManager.cpp -c

Event.o: Event.cpp
	${CXX} ${FLAGS} Event.cpp -c

User.o: User.cpp
	${CXX} ${FLAGS} User.cpp -c

clean: 
	rm -rf *.o main