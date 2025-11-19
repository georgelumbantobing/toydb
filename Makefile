CC      = gcc
CFLAGS  = -O2 -Wall -Wextra -std=c11
TARGET  = toydb
SRC     = src/toydb.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
