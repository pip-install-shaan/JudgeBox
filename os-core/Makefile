CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET = judgebox-core
SOURCES = src/main.cpp src/compiler.cpp src/executor.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	@echo "Building JudgeBox..."
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
	@echo "Build successful: $(TARGET)"

clean:
	rm -f $(TARGET)
	@echo "Build files cleaned."

.PHONY: all clean
