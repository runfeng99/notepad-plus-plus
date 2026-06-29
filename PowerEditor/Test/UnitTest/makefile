# Makefile for PowerEditor unit tests
# Uses Catch2 (single header) for test framework

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wno-unknown-pragmas -g -O0

# Platform-specific defines for cross-platform compilation
DEFINES = -DSHA1_NO_UTILITY_FUNCTIONS -DSHA1_NO_STL_FUNCTIONS

# Include paths
INCLUDES = -I. \
           -I../../src \
           -I../../src/MISC/sha1 \
           -I../../src/MISC/sha2 \
           -I../../src/MISC/md5 \
           -I../../../scintilla/include \
           -I../../../scintilla/test/unit

# Source files
TEST_SOURCES = unitTest.cpp \
               testSha256.cpp \
               testMd5.cpp \
               testSha1.cpp \
               testEncodingMapper.cpp

# Source files from the main project needed for testing
SRC_SOURCES = ../../src/MISC/sha2/sha-256.cpp \
              ../../src/MISC/sha1/sha1.cpp

# Object files
TEST_OBJECTS = $(TEST_SOURCES:.cpp=.o)
SRC_OBJECTS = sha-256.o sha1.o

TARGET = unitTest

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(TEST_OBJECTS) $(SRC_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Test source compilation
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

# Project source compilation
sha-256.o: ../../src/MISC/sha2/sha-256.cpp
	$(CXX) $(CXXFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

sha1.o: ../../src/MISC/sha1/sha1.cpp
	$(CXX) $(CXXFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
