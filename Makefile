CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = rsvp
SRC = rsvp_main.cc
PREFIX ?= /usr/local
BINDIR ?= $(PREFIX)/bin

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	mkdir -p $(BINDIR)
	cp $(TARGET) $(BINDIR)
	chmod +x $(BINDIR)/$(TARGET)

test: all
	cat test.txt | ./$(TARGET)
