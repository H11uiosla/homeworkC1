#include "module_a4.h"

void merge_arrays(const int first[], int first_count,
                  const int second[], int second_count,
                  int result[], int *result_count)
{
    int first_start = 0;
    int second_start = first_count;

    /* В примерах А4 группы передаются в обоих порядках.
       В результате группа чётных всегда идёт первой. */
    if (first_count > 0 && first[0] % 2 != 0)
    {
        first_start = second_count;
        second_start = 0;
    }

    for (int i = 0; i < first_count; i++)
        result[first_start + i] = first[i];

    for (int i = 0; i < second_count; i++)
        result[second_start + i] = second[i];

    *result_count = first_count + second_count;
}
