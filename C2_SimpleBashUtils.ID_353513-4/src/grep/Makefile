CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = s21_grep
SOURCE = s21_grep.c

.PHONY: all clean rebuild test

all: $(TARGET)

$(TARGET):
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all

test: $(TARGET)
	chmod +x test_grep.sh
	./test_grep.sh