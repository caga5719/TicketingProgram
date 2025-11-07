CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g

TARGET = eventpass

SOURCES = main.cpp EventManager.cpp User.cpp Event.cpp Transaction.cpp

OBJECTS = $(SOURCES:.cpp=.o)

HEADERS = EventManager.h User.h Event.h Transaction.h

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files in SOURCE to object files automatically
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
