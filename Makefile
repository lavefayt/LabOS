CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude

TARGET = labos
SRC = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)