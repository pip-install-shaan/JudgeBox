CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET = judgebox-core
SOURCES = src/main.cpp src/compiler.cpp src/executor.cpp

TEST_TARGET = tests/executor_test
TEST_HELPER = tests/terminate_child

all: $(TARGET)

$(TARGET): $(SOURCES)
	@echo "Building JudgeBox..."
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
	@echo "Build successful: $(TARGET)"

$(TEST_HELPER): tests/terminate_child.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(TEST_TARGET): tests/executor_test.cpp src/executor.cpp include/executor.hpp
	$(CXX) $(CXXFLAGS) tests/executor_test.cpp src/executor.cpp -o $@

test: $(TEST_HELPER) $(TEST_TARGET)
	@echo "Running US-04 tests..."
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(TEST_HELPER)
	@echo "Build files cleaned."

.PHONY: all test clean
