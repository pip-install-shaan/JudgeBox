CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET = judgebox-core
SOURCE = src/main.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	@echo "Building JudgeBox OS Core..."
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)
	@echo "Build successful: $(TARGET)"

clean:
	rm -f $(TARGET)
	@echo "Build files cleaned."

.PHONY: all clean
