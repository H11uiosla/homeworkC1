#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "module_a1.h"

static int is_separator(char c) {
  return c == ' ';
}

static int is_number_char(char c) {
  return isdigit((unsigned char)c) || c == '-';
}

static ReturnCode parse_integer(const char *token, int *value) {
  char *end = NULL;
  long parsed = 0;
  ReturnCode rc = RC_OK;

  errno = 0;
  parsed = strtol(token, &end, 10);

  if ((errno == ERANGE) || (parsed < INT_MIN) || (parsed > INT_MAX)) {
    rc = RC_INVALID_FILE;
  } else if ((end == token) || (*end != '\0')) {
    rc = RC_INVALID_FILE;
  } else {
    *value = (int)parsed;
  }
  return rc;
}

ReturnCode read_and_split(const char *line, int *even, int *even_len, int *odd,  int *odd_len) {
  int rc = RC_OK;
  int count = 0;
  int i = 0;
  int len = (int)strlen(line);
  int token_start = -1;
  char token[MAX_NUMBER_LEN];
  int token_len = 0;
  int value = 0;

  *even_len = 0;
  *odd_len = 0;

  while (i <= len && rc == RC_OK) {
    int at_end = (i == len);
    char c = at_end ? '\0' : line[i];

    if (is_separator(c) || at_end) {
      if (token_start >= 0) {
        token_len = i - token_start;
        if (token_len <= 0 || token_len >= MAX_NUMBER_LEN) {
          rc = RC_INVALID_FILE;
        } else {
          memcpy(token, line + token_start, (size_t)token_len);
          token[token_len] = '\0';

          rc = parse_integer(token, &value);
          if (rc == RC_OK) {
            count++;
            if (count > MAX_NUMBERS_PER_LINE) {
              rc = RC_INVALID_FILE;
            } else if (value % EVEN_DIVISOR == 0) {
              even[*even_len] = value;
              (*even_len)++;
            } else {
              odd[*odd_len] = value;
              (*odd_len)++;
            }
          }
        }
        token_start = -1;
      }
    } else if (is_number_char(c)) {
      if (token_start < 0) {
        token_start = i;
      }
    } else {
      rc = RC_INVALID_FILE;
    }
    i++;
  }
  return rc;
}
