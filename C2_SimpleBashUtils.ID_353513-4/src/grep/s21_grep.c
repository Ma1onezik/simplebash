#include "s21_grep.h"

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
  grep_flags flags;
  init_flags(&flags);

  if (!check_arguments(argc)) {
    parse_options(argc, argv, &flags);
    if (argc > optind) {
      file_processing(argc, argv, &flags);
    } else {
      fprintf(stderr, "No files specified\n");
    }
  }
  return 0;
}

void init_flags(grep_flags* flags) {
  flags->e = false;
  flags->i = false;
  flags->l = false;
  flags->h = false;
  flags->v = false;
  flags->c = false;
  flags->n = false;
  flags->s = false;
  flags->f = false;
  flags->o = false;
  flags->pattern_count = 0;
}

int check_arguments(int argc) {
  int exit_fl = 0;
  if (argc < 2) {
    fprintf(stderr,
            "usage: s21_grep [-eivclnhsfo] [-e pattern] [-f file] [pattern] "
            "[file ...]\n");
    exit_fl = 1;
  }
  return exit_fl;
}

void add_pattern(grep_flags* flags, const char* pattern) {
  if (flags->pattern_count < MAX_PATTERNS && pattern != NULL &&
      strlen(pattern) > 0) {
    strncpy(flags->patterns[flags->pattern_count], pattern, SIZE - 1);
    flags->patterns[flags->pattern_count][SIZE - 1] = '\0';
    flags->pattern_count++;
  }
}

void read_patterns_from_file(grep_flags* flags, const char* filename) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    if (!flags->s) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
    return;
  }

  char line[SIZE];
  while (fgets(line, sizeof(line), file)) {
    line[strcspn(line, "\n")] = '\0';
    if (strlen(line) > 0) {
      add_pattern(flags, line);
    }
  }
  fclose(file);
}

int parse_options(int argc, char* argv[], grep_flags* flags) {
  int opt;
  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (opt) {
      case 'i':
        flags->i = true;
        break;
      case 'e':
        flags->e = true;
        add_pattern(flags, optarg);
        break;
      case 'v':
        flags->v = true;
        break;
      case 'c':
        flags->c = true;
        break;
      case 'l':
        flags->l = true;
        break;
      case 'n':
        flags->n = true;
        break;
      case 'h':
        flags->h = true;
        break;
      case 's':
        flags->s = true;
        break;
      case 'f':
        flags->f = true;
        read_patterns_from_file(flags, optarg);
        break;
      case 'o':
        flags->o = true;
        break;
      case '?':
        fprintf(stderr, "s21_grep: invalid option -- '%c'\n", optopt);
        return 1;
    }
  }

  if (flags->pattern_count == 0 && optind < argc) {
    add_pattern(flags, argv[optind]);
    optind++;
  }

  if (flags->pattern_count == 0) {
    fprintf(stderr, "s21_grep: no pattern specified\n");
    return 1;
  }

  return 0;
}

void file_processing(int argc, char* argv[], grep_flags* flags) {
  int files_count = argc - optind;

  for (int i = optind; i < argc; i++) {
    FILE* file = fopen(argv[i], "r");
    if (file == NULL) {
      if (!flags->s) {
        fprintf(stderr, "s21_grep: %s: No such file or directory\n", argv[i]);
      }
    } else {
      process_file(file, flags, files_count, argv[i]);
      fclose(file);
    }
  }
}

void process_file(FILE* file, grep_flags* flags, int files_count,
                  char* filename) {
  char line[SIZE];
  int line_num = 1;
  int match_count = 0;
  int error_flag = 0;

  while (fgets(line, sizeof(line), file) && !error_flag) {
    line[strcspn(line, "\n")] = '\0';
    char* result =
        process_line(line, flags, filename, &error_flag, files_count, line_num);

    if (result != NULL && !error_flag) {
      match_count++;

      if (flags->l) {
        printf("%s\n", filename);
        break;
      }

      if (!flags->c) {
        if (files_count > 1 && !flags->h) {
          printf("%s:", filename);
        }

        if (flags->n) {
          printf("%d:", line_num);
        }

        printf("%s\n", result);
      }
    }
    line_num++;
  }

  if (flags->c && !error_flag) {
    if (files_count > 1 && !flags->h) {
      printf("%s:", filename);
    }

    if (flags->l && match_count > 0) {
      printf("1\n%s\n", filename);
    } else {
      printf("%d\n", match_count);
    }
  }
}

char* process_line(char* line, grep_flags* flags, char* filename,
                   int* error_flag, int files_count, int line_num) {
  regex_t regex;
  int match_found = 0;
  int regex_flags = REG_EXTENDED;
  regmatch_t pmatch[1];

  if (flags->i) {
    regex_flags |= REG_ICASE;
  }

  for (int i = 0; i < flags->pattern_count && !match_found; i++) {
    int comp_result = regcomp(&regex, flags->patterns[i], regex_flags);
    if (comp_result != 0) {
      char error_buffer[100];
      regerror(comp_result, &regex, error_buffer, sizeof(error_buffer));
      if (!flags->s) {
        fprintf(stderr, "s21_grep: regex compilation error: %s\n",
                error_buffer);
      }
      *error_flag = 1;
      regfree(&regex);
      return NULL;
    }

    if (flags->o && !flags->v && !flags->c && !flags->l) {
      char* cursor = line;
      int found_in_line = 0;

      while (regexec(&regex, cursor, 1, pmatch, 0) == 0) {
        found_in_line = 1;
        int start = pmatch[0].rm_so;
        int end = pmatch[0].rm_eo;

        if (files_count > 1 && !flags->h) {
          printf("%s:", filename);
        }

        if (flags->n) {
          printf("%d:", line_num);
        }

        printf("%.*s\n", end - start, cursor + start);

        cursor += end;
        if (start == end) {
          if (*cursor != '\0') {
            cursor++;
          } else {
            break;
          }
        }
      }

      regfree(&regex);
      return found_in_line ? line : NULL;
    }

    int exec_result = regexec(&regex, line, 0, NULL, 0);
    if (exec_result == 0) {
      match_found = 1;
    } else if (exec_result != REG_NOMATCH) {
      char error_buffer[100];
      regerror(exec_result, &regex, error_buffer, sizeof(error_buffer));
      if (!flags->s) {
        fprintf(stderr, "s21_grep: regex execution error: %s\n", error_buffer);
      }
      *error_flag = 1;
      regfree(&regex);
      return NULL;
    }

    regfree(&regex);
  }

  if (flags->v) {
    match_found = !match_found;
  }

  return match_found ? line : NULL;
}