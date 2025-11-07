CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET = eventpass

TEST_TARGET = test

SOURCES = main.cpp EventManager.cpp User.cpp Event.cpp Transaction.cpp

TEST_SOURCES = test.cpp EventManager.cpp User.cpp Event.cpp Transaction.cpp

OBJECTS = $(SOURCES:.cpp=.o)
TEST_OBJECTS = $(TEST_SOURCES:.cpp=.o)

HEADERS = EventManager.h User.h Event.h Transaction.h

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

$(TEST_TARGET): $(TEST_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_OBJECTS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TEST_OBJECTS) $(TARGET) $(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

run-tests: $(TEST_TARGET)
	./$(TEST_TARGET)

test-verbose: $(TEST_TARGET)
	./$(TEST_TARGET) -s

build-all: $(TARGET) $(TEST_TARGET)
