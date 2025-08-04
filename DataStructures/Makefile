# Windows Makefile for Library Management System
CXX = g++
CXXFLAGS = -std=c++11 -Wall

# Source files
SRCS = LibrarySystem.cpp \
       Book.cpp \
       BookList.cpp \
       BookQueue.cpp \
       BookRecommendationSystem.cpp \
       BookStack.cpp \
       BookTree.cpp \
       CircularList.cpp \
       main.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = library_system.exe

# Main target
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Pattern rule for object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

# Clean target
clean:
	del /F /Q *.o $(TARGET)

.PHONY: clean 