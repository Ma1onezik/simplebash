#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct flags {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
};

void p_file(char* f_name, struct flags* flags);
int main(int argc, char* argv[]) {
  struct flags flags = {0};
  struct option long_options[] = {
      {"number-nonblank", 0, NULL, 'b'},
      {"number", 0, NULL, 'n'},
      {"squeeze-blank", 0, NULL, 's'},
  };
  int opt = 0;
  while ((opt = getopt_long(argc, argv, "+beEnstTv", long_options, NULL)) !=
         -1) {
    switch (opt) {
      case 'b':
        flags.b = 1;
        break;
      case 'e':
        flags.e = 1;
        flags.v = 1;
        break;
      case 'E':
        flags.e = 1;
        break;
      case 'n':
        flags.n = 1;
        break;
      case 's':
        flags.s = 1;
        break;
      case 't':
        flags.t = 1;
        flags.v = 1;
        break;
      case 'T':
        flags.t = 1;
        break;
      case 'v':
        flags.v = 1;
        break;
      default:
        exit(1);
    }
  }
  for (; optind < argc; optind++) {
    p_file(argv[optind], &flags);
  }
  return 0;
}

void p_file(char* f_name, struct flags* fl) {
  if (fl->b && fl->n) fl->n = 0;
  FILE* file = fopen(f_name, "r");
  int current, str_count = 1;
  int previous = 1;
  int empty_str = 0;
  int first_str = 1;
  if (file != NULL) {
    while ((current = fgetc(file)) != EOF) {
      if (fl->s) {
        if (first_str) empty_str++;
        if (current == '\n') empty_str++;
        if (current != '\n') empty_str = 0;
      }
      if (current == '\n') {
        if (!fl->s || empty_str <= 2) {
          if (fl->n && (previous == '\n' || first_str))
            printf("%6d\t", str_count++);
          if (fl->e) {
            if (fl->b && (previous == '\n' || first_str))
              printf("\t$");
            else
              printf("$");
          }
          printf("%c", current);
        }
      } else {
        if ((previous == '\n' || first_str) && (fl->b || fl->n))
          printf("%6d\t", str_count++);
        if (fl->t && current == '\t')
          printf("^I");
        else if (fl->v) {
          if (current < 32 && current != 9 && current != 10)
            printf("^%c", current + 64);
          else if (current > 127 && current < 160)
            printf("M-^%c", current - 64);
          else if (current == 127)
            printf("^%c", current - 64);
          else
            putchar(current);
        } else
          putchar(current);
      }
      previous = current;
      first_str = 0;
    }
    fclose(file);
  } else {
    printf("No such file");
  }
}

// #include "s21_cat.h"

// #include <getopt.h>
// #include <stdio.h>
// #include <stdlib.h>

// int main(int argc, char* argv[]) {
//   cat_flags flags = {false, false, false, false, false, false};
//   parse_options(argc, argv, &flags);
//   process_files(argc, argv, &flags);
//   return 0;
// }

// void parse_options(int argc, char* argv[], cat_flags* flags) {
//   int opt;
//   struct option long_options[] = {{"number-nonblank", 0, 0, 'b'},
//                                   {"number", 0, 0, 'n'},
//                                   {"squeeze-blank", 0, 0, 's'},
//                                   {0, 0, 0, 0}};

//   while ((opt = getopt_long(argc, argv, "benstvET", long_options, 0)) != -1)
//   {
//     switch (opt) {
//       case 'b':
//         flags->b = true;
//         break;
//       case 'e':
//         flags->e = true;
//         flags->show_nonprinting = true;
//         break;
//       case 'E':
//         flags->e = true;
//         break;
//       case 'n':
//         flags->n = true;
//         break;
//       case 's':
//         flags->s = true;
//         break;
//       case 't':
//         flags->t = true;
//         flags->show_nonprinting = true;
//         break;
//       case 'T':
//         flags->t = true;
//         break;
//       case 'v':
//         flags->show_nonprinting = true;
//         break;
//       default:
//         break;
//     }
//   }
// }

// void process_files(int argc, char* argv[], cat_flags* flags) {
//   for (int i = optind; i < argc; i++) {
//     FILE* file = fopen(argv[i], "r");
//     if (file) {
//       process_file(file, flags);
//       fclose(file);
//     } else {
//       printf("%s: no such file or directory!\n", argv[i]);
//     }
//   }
// }

// void process_file(FILE* file, cat_flags* flags) {
//   int str_count = 1, nonbl_str_count = 1, blankstr_count = 0;
//   int current = '\0', previous = '\n';

//   if (flags->b) flags->n = false;

//   current = fgetc(file);

//   while (current != EOF) {
//     if (previous == '\n' && current == '\n')
//       blankstr_count++;
//     else
//       blankstr_count = 0;

//     if (flags->s && blankstr_count == 2) {
//       while ((current = fgetc(file)) == '\n') continue;
//       blankstr_count = 0;
//       if (current == EOF) break;
//     }

//     if (flags->b && previous == '\n' && current != '\n') {
//       printf("%6d\t", nonbl_str_count++);
//     }

//     if (flags->n && previous == '\n') {
//       printf("%6d\t", str_count++);
//     }

//     if (flags->e && current == '\n') printf("$");

//     if (current < 32 && current != 9 && current != 10 &&
//         flags->show_nonprinting)
//       printf("^%c", current + 64);
//     else if (current > 127 && current < 160 && flags->show_nonprinting)
//       printf("M-^%c", current - 64);
//     else if (current == 127 && flags->show_nonprinting)
//       printf("^%c", current - 64);
//     else if (current == '\t' && flags->t)
//       printf("^I");
//     else
//       printf("%c", current);

//     previous = current;
//     current = fgetc(file);
//   }
// }
