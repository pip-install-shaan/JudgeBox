
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET = judgebox-core

SOURCES = src/main.cpp src/compiler.cpp src/executor.cpp \
          src/testcase_manager.cpp src/output_comparator.cpp \
          src/verdict_generator.cpp

TEST_TARGET = tests/executor_test
TEST_HELPER = tests/terminate_child
TESTCASE_TARGET = tests/testcase_manager_test
INPUT_READER = tests/input_reader
INPUT_TEST = tests/input_delivery_test
COMPARATOR_TEST = tests/output_comparator_test
TIMEOUT_HELPER = tests/infinite_loop
TIMEOUT_TEST = tests/timeout_test
VERDICT_TEST = tests/verdict_generator_test
MEMORY_HELPER = tests/memory_hog
MEMORY_TEST = tests/memory_limit_test

# US-21 Process Management Tests
US21_STDIN_HELPER = tests/us21_close_stdin
US21_DESCENDANT_HELPER = tests/us21_descendant
US21_TEST = tests/us21_process_management_test
US21_TESTS = $(US21_STDIN_HELPER) $(US21_DESCENDANT_HELPER) $(US21_TEST)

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

$(TIMEOUT_HELPER): tests/infinite_loop.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(TIMEOUT_TEST): tests/timeout_test.cpp src/executor.cpp include/executor.hpp
	$(CXX) $(CXXFLAGS) tests/timeout_test.cpp src/executor.cpp -o $@

$(VERDICT_TEST): tests/verdict_generator_test.cpp src/verdict_generator.cpp src/executor.cpp src/output_comparator.cpp
	$(CXX) $(CXXFLAGS) tests/verdict_generator_test.cpp src/verdict_generator.cpp src/executor.cpp src/output_comparator.cpp -o $@

$(MEMORY_HELPER): tests/memory_hog.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(MEMORY_TEST): tests/memory_limit_test.cpp src/executor.cpp include/executor.hpp
	$(CXX) $(CXXFLAGS) tests/memory_limit_test.cpp src/executor.cpp -o $@

# US-21 helper and test
$(US21_STDIN_HELPER): tests/us21_close_stdin.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(US21_DESCENDANT_HELPER): tests/us21_descendant.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(US21_TEST): tests/us21_process_management_test.cpp src/executor.cpp include/executor.hpp
	$(CXX) $(CXXFLAGS) tests/us21_process_management_test.cpp src/executor.cpp -o $@

test: $(TARGET) $(TEST_HELPER) $(TEST_TARGET) $(TESTCASE_TARGET) \
      $(INPUT_READER) $(INPUT_TEST) $(COMPARATOR_TEST) \
      $(TIMEOUT_HELPER) $(TIMEOUT_TEST) $(VERDICT_TEST) \
      $(MEMORY_HELPER) $(MEMORY_TEST) $(US21_TESTS)

	@echo "Running US-04 tests..."
	./$(TEST_TARGET)

	@echo "Running US-05 tests..."
	./$(TESTCASE_TARGET)

	@echo "Running US-06 tests..."
	./$(INPUT_TEST)

	@echo "Running US-10 tests..."
	./$(COMPARATOR_TEST)

	@echo "Running US-11 Timeout Tests..."
	./$(TIMEOUT_TEST)

	@echo "Running US-11 Verdict Tests..."
	./$(VERDICT_TEST)

	@echo "Running US-20 Memory Limit Tests..."
	./$(MEMORY_TEST)

	@echo "Running US-15 JSON Integration Tests..."
	bash tests/evaluate_json_test.sh

	@echo "Running US-19 Request Validation Tests..."
	bash tests/us19_request_test.sh

	@echo "Running US-21 Process Management Tests..."
	./$(US21_TEST)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(TEST_HELPER) $(TESTCASE_TARGET) \
	      $(INPUT_READER) $(INPUT_TEST) $(COMPARATOR_TEST) \
	      $(TIMEOUT_HELPER) $(TIMEOUT_TEST) $(VERDICT_TEST) \
	      $(MEMORY_HELPER) $(MEMORY_TEST) \
	      $(US21_TESTS) submission.out

.PHONY: all test clean
