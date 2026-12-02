#include <stdio.h>
#include <string.h>

#include "common.h"
#include "module_a1.h"
#include "module_a2.h"
#include "module_a3.h"
#include "module_a4.h"
#include "module_a5.h"

#define MAX_LINE_LEN 256

static int is_blank_line(const char *line) {
  int blank = 1;
  for (int i = 0; line[i] != '\0' && blank; i++) {
    if (line[i] != ' ' && line[i] != '\n' && line[i] != '\r' && line[i] != '\t') {
      blank = 0;
    }
  }
  return blank;
}

static void strip_newline(char *line) {
  size_t len = strlen(line);
  while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
    line[len - 1] = '\0';
    len--;
  }
}

int main(void) {
  FILE *fin = NULL;
  FILE *fout = NULL;
  char line[MAX_LINE_LEN];
  char input_name[MAX_FILENAME_LEN];
  char output_name[MAX_FILENAME_LEN];
  int even[MAX_NUMBERS_PER_LINE];
  int odd[MAX_NUMBERS_PER_LINE];
  int merged[MAX_NUMBERS_PER_LINE];
  int even_len = 0;
  int odd_len = 0;
  int merged_len = 0;
  int first = 0;
  ReturnCode rc = RC_OK;
  int result = 0;

  printf("Enter input file name: ");
  if (fgets(input_name, sizeof(input_name), stdin) == NULL) {
    printf("Error reading file name\n");
    return RC_OPEN_ERROR;
  }
  strip_newline(input_name);

  printf("Enter output file name: ");
  if (fgets(output_name, sizeof(output_name), stdin) == NULL) {
    printf("Error reading file name\n");
    return RC_OPEN_ERROR;
  }
  strip_newline(output_name);

  fin = fopen(input_name, "r");
  if (fin == NULL) {
    printf("File not found\n");
    printf(input_name);
    return RC_FILE_NOT_FOUND;
  }

  first = fgetc(fin);
  if (first == EOF) {
    printf("File is empty\n");
    fclose(fin);
    return RC_FILE_EMPTY;
  }
  ungetc(first, fin);

  fout = fopen(output_name, "w");
  if (fout == NULL) {
    printf("Error opening output file\n");
    fclose(fin);
    return RC_OPEN_ERROR;
  }

  while (fgets(line, sizeof(line), fin) != NULL && rc == RC_OK) {
    strip_newline(line);

    if (is_blank_line(line)) {
      continue;
    }

    rc = read_and_split(line, even, &even_len, odd, &odd_len);
    if (rc != RC_OK) {
      printf("Invalid file\n");
    } else {
      if (even_len > 0) {
        sort_even(even, even_len);
      }
      if (odd_len > 0) {
        sort_odd(odd, odd_len);
      }
      merge_arrays(even, even_len, odd, odd_len, merged, &merged_len);
      write_array(fout, merged, merged_len);
    }
  }

  fclose(fin);
  fclose(fout);

  if (rc == RC_OK) {
    printf("Processing completed successfully\n");
    result = RC_OK;
  } else {
    result = rc;
  }
  return result;
}
