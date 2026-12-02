#include "module_a1.h"
#include "common.h"
#include <assert.h>
#include <limits.h>

int start_reading(FILE *input, int *ch)
{
    int rc = OK;

    assert(input != NULL);

    *ch = fgetc(input);
    if (*ch == EOF)
    {
        if (ferror(input))
            rc = ERR_INPUT;
        else
            rc = ERR_EMPTY;
    }

    return rc;
}

static int is_digit(int ch)
{
    return ch >= '0' && ch <= '9';
}

static int is_space(int ch)
{
    return ch == ' ' || ch == '\t';
}

static int is_line_end(int ch)
{
    return ch == '\n' || ch == '\r' || ch == EOF;
}

static int read_number(FILE *input, int *ch, int *number)
{
    int rc = OK;
    int negative = (*ch == '-');
    int limit = negative ? INT_MIN : -INT_MAX;
    int value = 0;

    if (*ch == '+' || *ch == '-')
        *ch = fgetc(input);

    if (!is_digit(*ch))
        rc = ERR_FORMAT;

    /* Копим значение со знаком минус, чтобы можно было прочитать INT_MIN.
       Проверяем границу до умножения и вычитания цифры. */
    while (rc == OK && is_digit(*ch))
    {
        int digit = *ch - '0';

        if (value < (limit + digit) / 10)
            rc = ERR_OVERFLOW;
        else
        {
            value = value * 10 - digit;
            *ch = fgetc(input);
        }
    }

    if (rc == OK && !is_space(*ch) && !is_line_end(*ch))
        rc = ERR_FORMAT;

    if (rc == OK)
        *number = negative ? value : -value;

    return rc;
}

int read_and_split(FILE *input, int *ch, int even[], int *even_count,
                   int odd[], int *odd_count)
{
    int rc = OK;
    int number;

    assert(input != NULL);
    assert(*ch != EOF);

    *even_count = 0;
    *odd_count = 0;

    while (rc == OK && !is_line_end(*ch))
    {
        if (is_space(*ch))
            *ch = fgetc(input);
        else if (*even_count + *odd_count == MAX_NUMBERS)
            rc = ERR_FORMAT;
        else
        {
            rc = read_number(input, ch, &number);

            if (rc == OK)
            {
                if (number % 2 == 0)
                    even[(*even_count)++] = number;
                else
                    odd[(*odd_count)++] = number;
            }
        }
    }

    if (rc == OK && *ch == '\r')
        *ch = fgetc(input);

    if (rc == OK && *ch == '\n')
        *ch = fgetc(input);

    if (ferror(input))
        rc = ERR_INPUT;

    return rc;
}
