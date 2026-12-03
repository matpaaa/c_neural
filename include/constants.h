#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <float.h>

#define DATA_PATH "data/energie_batiment.csv"
#define NB_DATA_ENTRIES 5
#define CSV_LINE_CAPACITY 256
#define CSV_INITIAL_CAPACITY 64
#define CSV_PRESENCE_COLUMN 4
#define CSV_SHUFFLE_SEED 42U
#define TRAIN_PERCENT 80

#define CSV_MIN_VALUES {18, -5, 20, 0, 0, 0}
#define CSV_MAX_VALUES {26, 40, 90, 1000, 1, DBL_MAX}

#endif
