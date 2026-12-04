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

typedef struct Dataset {
    Data *data;
    Data *train;
    Data *test;
    int count;
    int train_count;
    int test_count;
    Normalization normalization;
} Dataset;

int prepare_data(const char *path, Dataset *dataset);
void free_dataset(Dataset *dataset);

int read_data_file(const char *path, Data **data, int *count);
void shuffle_data(Data *data, int count);
int normalize_data(Data *data, int count, int train_count, Normalization *normalization);

#endif
