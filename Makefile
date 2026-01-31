# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc -Iinclude -Ithird_party/mingw-std-threads

# Detect OS for platform-specific flags
ifeq ($(OS),Windows_NT)
    # Windows/MinGW flags
    # _WIN32_WINNT=0x0601 target Windows 7 or later to ensure condition variable support
    CXXFLAGS += -D_WIN32_WINNT=0x0601
    TARGET = multithreaded_system.exe
    RM = del /Q
else
    # Linux/Mac flags
    CXXFLAGS += -pthread
    TARGET = multithreaded_system
    RM = rm -f
endif

# Source files
SRCS = src/main.cpp
OBJS = $(SRCS:.cpp=.o)

# Build rules
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	$(RM) $(TARGET) *.o
