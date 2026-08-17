CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = bucketsort
SRCS = bucketsort.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
