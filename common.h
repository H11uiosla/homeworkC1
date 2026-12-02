#ifndef COMMON_H
#define COMMON_H

#define MAX_NUMBERS_PER_LINE 10
#define MAX_INT_VALUE 2147483647
#define MIN_INT_VALUE (-2147483647 - 1)
#define MAX_NUMBER_LEN 12
#define MAX_FILENAME_LEN 256

typedef enum {
    RC_OK = 0,
    RC_INVALID_FILE,
    RC_FILE_NOT_FOUND,
    RC_FILE_EMPTY,
    RC_OPEN_ERROR
} ReturnCode;

#define EVEN_DIVISOR          2
#define STEP                  1

#endif // COMMON_H
