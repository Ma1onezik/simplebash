#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 1024
#define MAX_PATTERNS 100

typedef struct {
  bool e;
  bool i;
  bool v;
  bool c;
  bool l;
  bool n;
  bool h;
  bool s;
  bool f;
  bool o;
  int pattern_count;
  char patterns[MAX_PATTERNS][SIZE];
} grep_flags;

void init_flags(grep_flags* flags);
int check_arguments(int argc);
int parse_options(int argc, char* argv[], grep_flags* flags);
void file_processing(int argc, char* argv[], grep_flags* flags);
void process_file(FILE* file, grep_flags* flags, int argc, char* filename);
char* process_line(char* line, grep_flags* flags, char* filename,
                   int* error_flag, int files_count, int line_num);
void add_pattern(grep_flags* flags, const char* pattern);
void read_patterns_from_file(grep_flags* flags, const char* filename);

#endif