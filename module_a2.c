#include "module_a2.h"
#include "common.h"
#include <assert.h>

void sort_even(const int values[], int count, int sorted[])
{
    assert(count > 0 && count <= MAX_NUMBERS);

    for (int i = 0; i < count; i++)
    {
        int value = values[i];
        int j = i;

        assert(value % 2 == 0);

        while (j > 0 && sorted[j - 1] > value)
        {
            sorted[j] = sorted[j - 1];
            j--;
        }

        sorted[j] = value;
    }
}
