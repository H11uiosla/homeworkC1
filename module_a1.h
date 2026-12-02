#ifndef MODULE_A1_H
#define MODULE_A1_H

#include <stdio.h>

/* Считывает первый символ файла и проверяет, есть ли данные. */
int start_reading(FILE *input, int *ch);

/* На входе ch содержит первый символ строки, на выходе — первый
   символ следующей строки или EOF. Длины массивов вычисляются заново. */
int read_and_split(FILE *input, int *ch, int even[], int *even_count,
                   int odd[], int *odd_count);

#endif
