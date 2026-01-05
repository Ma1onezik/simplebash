CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = s21_cat
SOURCE = s21_cat.c

.PHONY: all clean rebuild test

all: s21_cat

s21_cat: $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all

test: s21_cat
	chmod +x test_cat.sh
	./test_cat.sh