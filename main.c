#include <stdio.h>
#include "common.h"
#include "module_a1.h"
#include "module_a2.h"
#include "module_a3.h"
#include "module_a4.h"
#include "module_a5.h"

static int process_line(FILE *input, FILE *output, int *ch)
{
    int even[MAX_NUMBERS], odd[MAX_NUMBERS];
    int sorted_even[MAX_NUMBERS], sorted_odd[MAX_NUMBERS];
    int merged[MAX_NUMBERS];
    int even_count, odd_count, merged_count;
    int rc = read_and_split(input, ch, even, &even_count, odd, &odd_count);

    if (rc == OK && even_count + odd_count > 0)
    {
        if (even_count > 0)
            sort_even(even, even_count, sorted_even);
        if (odd_count > 0)
            sort_odd(odd, odd_count, sorted_odd);

        merge_arrays(sorted_even, even_count, sorted_odd, odd_count,
                     merged, &merged_count);
        rc = write_to_file(output, merged, merged_count);
    }

    return rc;
}

static void print_result(int rc)
{
    if (rc == OK)
        puts("Обработка завершена успешно");
    else if (rc == ERR_INPUT)
        puts("Файл не найден");
    else if (rc == ERR_EMPTY)
        puts("Файл пуст");
    else if (rc == ERR_FORMAT)
        puts("Некорректный файл");
    else if (rc == ERR_OVERFLOW)
        puts("Ошибка: переполнение типа данных");
    else if (rc == ERR_OUTPUT)
        puts("Ошибка записи выходного файла");
}

int main(void)
{
    FILE *input = fopen("input.txt", "r");
    FILE *output = NULL;
    int rc = OK;
    int ch = EOF;

    if (input == NULL)
        rc = ERR_INPUT;
    else
        rc = start_reading(input, &ch);

    if (rc == OK)
    {
        output = fopen("output.txt", "w");
        if (output == NULL)
            rc = ERR_OUTPUT;
    }

    while (rc == OK && ch != EOF)
        rc = process_line(input, output, &ch);

    if (input != NULL)
        fclose(input);
    if (output != NULL && fclose(output) != 0 && rc == OK)
        rc = ERR_OUTPUT;

    print_result(rc);
    return rc;
}
