CXX = g++
CXXFLAGS = -Wall -O2

SRC = main.cpp BibFile.cpp Publication.cpp
HDR = BibFile.h Publication.h mystring_utils.h parsing_io.h
OBJ = $(SRC:.cpp=.o)
TARGET = bibparse

all: $(TARGET)

$(TARGET): $(OBJ)
    $(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp $(HDR)
    $(CXX) $(CXXFLAGS) -c $<

clean:
    del /Q *.o *.exe bibparse 2>nul || rm -f *.o bibparse

.PHONY: all clean