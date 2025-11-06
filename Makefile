CXX = g++ 
FLAGS = -std=c++17 -Wall -Werror -Wpedantic

all: main

main: main.cpp EventManager.o Event.o User.o Transaction.o
	${CXX} ${FLAGS} main.cpp EventManager.o Event.o User.o Transaction.o -o main

EventManager.o: EventManager.cpp
	${CXX} ${FLAGS} EventManager.cpp -c

Event.o: Event.cpp
	${CXX} ${FLAGS} Event.cpp -c

User.o: User.cpp
	${CXX} ${FLAGS} User.cpp -c

Transaction.o: Transaction.cpp
	${CXX} ${FLAGS} Transaction.cpp -c

clean: 
	rm -rf *.o main