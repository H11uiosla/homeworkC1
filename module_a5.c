#include "module_a5.h"
#include "common.h"
#include <assert.h>

int write_to_file(FILE *output, const int values[], int count)
{
    int rc = OK;

    assert(output != NULL);
    assert(!ferror(output));

    for (int i = 0; i < count && rc == OK; i++)
    {
        if (i > 0 && fputc(' ', output) == EOF)
            rc = ERR_OUTPUT;

        if (rc == OK && fprintf(output, "%d", values[i]) < 0)
            rc = ERR_OUTPUT;
    }

    if (rc == OK && fputc('\n', output) == EOF)
        rc = ERR_OUTPUT;

    return rc;
}
