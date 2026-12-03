#ifndef CSV_H
#define CSV_H

#include "constants.h"

typedef struct Data {
    double value[NB_DATA_ENTRIES];
    double result;
} Data;

typedef struct Normalization {
    double min[NB_DATA_ENTRIES + 1];
    double max[NB_DATA_ENTRIES + 1];
} Normalization;

int read_data_file(const char *path, Data **data, int *count);
void shuffle_data(Data *data, int count);
int normalize_data(Data *data, int count, int train_count, Normalization *normalization);

#endif
