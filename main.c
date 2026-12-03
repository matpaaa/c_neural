#include "include/csv.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Data *data;
    size_t count;

    if (read_data_file(DATA_PATH, &data, &count) != 0) {
        return EXIT_FAILURE;
    }

    shuffle_data(data, count);

    printf("%zu mesures valides chargées\n", count);
    free(data);
    return EXIT_SUCCESS;
}
