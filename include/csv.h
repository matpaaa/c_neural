#ifndef CSV_H
#define CSV_H

#include "constants.h"

#include <stddef.h>

typedef struct Data {
    double value[NB_DATA_ENTRIES];
    double result;
} Data;

int read_data_file(const char *path, Data **data, size_t *count);
void shuffle_data(Data *data, size_t count);

#endif
