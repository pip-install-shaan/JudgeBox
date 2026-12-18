
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET = judgebox-core
SOURCES = src/main.cpp src/compiler.cpp src/executor.cpp src/output_comparator.cpp

TEST_TARGET = tests/executor_test
TEST_HELPER = tests/terminate_child
TESTCASE_TARGET = tests/testcase_manager_test
INPUT_READER = tests/input_reader
INPUT_TEST = tests/input_delivery_test
COMPARATOR_TEST = tests/output_comparator_test

all: $(TARGET)

$(TARGET): $(SOURCES)
	@echo "Building JudgeBox..."
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
	@echo "Build successful: $(TARGET)"

$(TEST_HELPER): tests/terminate_child.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(TEST_TARGET): tests/executor_test.cpp src/executor.cpp include/executor.hpp
	$(CXX) $(CXXFLAGS) tests/executor_test.cpp src/executor.cpp -o $@

$(TESTCASE_TARGET): tests/testcase_manager_test.cpp src/testcase_manager.cpp include/testcase_manager.hpp include/testcase.hpp
	$(CXX) $(CXXFLAGS) tests/testcase_manager_test.cpp src/testcase_manager.cpp -o $@

$(INPUT_READER): tests/input_reader.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(INPUT_TEST): tests/input_delivery_test.cpp src/executor.cpp include/executor.hpp
	$(CXX) $(CXXFLAGS) tests/input_delivery_test.cpp src/executor.cpp -o $@

$(COMPARATOR_TEST): tests/output_comparator_test.cpp src/output_comparator.cpp src/testcase_manager.cpp include/output_comparator.hpp include/testcase_manager.hpp include/testcase.hpp
	$(CXX) $(CXXFLAGS) tests/output_comparator_test.cpp src/output_comparator.cpp src/testcase_manager.cpp -o $@

test: $(TEST_HELPER) $(TEST_TARGET) $(TESTCASE_TARGET) $(INPUT_READER) $(INPUT_TEST) $(COMPARATOR_TEST)
	@echo "Running US-04 tests..."
	./$(TEST_TARGET)
	@echo "Running US-05 tests..."
	./$(TESTCASE_TARGET)
	@echo "Running US-06 tests..."
	./$(INPUT_TEST)
	@echo "Running US-10 tests..."
	./$(COMPARATOR_TEST)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(TEST_HELPER) $(TESTCASE_TARGET) $(INPUT_READER) $(INPUT_TEST) $(COMPARATOR_TEST)
	@echo "Build files cleaned."

.PHONY: all test clean

