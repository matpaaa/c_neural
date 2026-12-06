#ifndef CSV_H
#define CSV_H

#include <float.h>

/* Constantes du module donnees */
#define DATA_PATH "data/energie_batiment.csv"
#define NB_DATA_ENTRIES 5
#define CSV_LINE_CAPACITY 256
#define CSV_INITIAL_CAPACITY 64
#define CSV_PRESENCE_COLUMN 4
#define CSV_SHUFFLE_SEED 42U
#define TRAIN_PERCENT 80

#define CSV_MIN_VALUES {18, -5, 20, 0, 0, 0}
#define CSV_MAX_VALUES {26, 40, 90, 1000, 1, DBL_MAX}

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
