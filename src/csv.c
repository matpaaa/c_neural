#include "../include/csv.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_line(FILE *file, char line[CSV_LINE_CAPACITY])
{
    int length = 0;
    int valid = 1;
    int character;

    while ((character = fgetc(file)) != EOF && character != '\n') {
        if (character == '\0' || length == CSV_LINE_CAPACITY - 1) {
            valid = 0;
        } else {
            line[length++] = (char)character;
        }
    }

    line[length] = '\0';
    if (!valid) {
        return -1;
    }
    return character != EOF || length != 0;
}

static int parse_sample(const char *line, Data *sample)
{
    static const double minimum[] = CSV_MIN_VALUES;
    static const double maximum[] = CSV_MAX_VALUES;
    double values[NB_DATA_ENTRIES + 1];

    for (int field = 0; field <= NB_DATA_ENTRIES; field++) {
        char *end;
        errno = 0;
        double number = strtod(line, &end);
        if (end == line || errno == ERANGE || !isfinite(number) ||
            number < minimum[field] || number > maximum[field]) {
            return 0;
        }

        while (isspace((unsigned char)*end)) {
            end++;
        }

        char separator = field == NB_DATA_ENTRIES ? '\0' : ',';
        if (*end != separator ||
            (field == CSV_PRESENCE_COLUMN && number != 0 && number != 1)) {
            return 0;
        }

        values[field] = number;
        line = end + 1;
    }

    memcpy(sample->value, values, sizeof sample->value);
    sample->result = values[NB_DATA_ENTRIES];
    return 1;
}

int read_data_file(const char *path, Data **data, int *count)
{
    *data = NULL;
    *count = 0;

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror(path);
        return -1;
    }

    char line[CSV_LINE_CAPACITY];
    Data *samples = NULL;
    int used = 0;
    int capacity = 0;
    int line_number = 1;
    int status;

    read_line(file, line);
    while ((status = read_line(file, line)) != 0) {
        Data sample;
        line_number++;

        if (status < 0 || !parse_sample(line, &sample)) {
            fprintf(stderr, "%s, ligne %d : mesure invalide ignorée\n", path, line_number);
            continue;
        }

        if (used == capacity) {
            if (capacity > INT_MAX / 2) {
                fprintf(stderr, "%s : trop de mesures\n", path);
                goto failure;
            }
            int new_capacity = capacity == 0 ? CSV_INITIAL_CAPACITY : capacity * 2;
            Data *resized = samples == NULL
                ? malloc(new_capacity * sizeof *samples)
                : realloc(samples, new_capacity * sizeof *samples);
            if (resized == NULL) {
                fprintf(stderr, "%s : allocation des mesures impossible\n", path);
                goto failure;
            }
            samples = resized;
            capacity = new_capacity;
        }

        samples[used++] = sample;
    }

    if (ferror(file)) {
        fprintf(stderr, "%s : erreur de lecture\n", path);
        goto failure;
    }

    fclose(file);
    *data = samples;
    *count = used;
    return 0;

failure:
    fclose(file);
    free(samples);
    return -1;
}

void shuffle_data(Data *data, int count)
{
    srand(CSV_SHUFFLE_SEED);
    for (int i = count; i > 1; i--) {
        int j = rand() % i;
        Data temporary = data[i - 1];
        data[i - 1] = data[j];
        data[j] = temporary;
    }
}

int normalize_data(Data *data, int count, int train_count, Normalization *normalization)
{
    if (train_count == 0 || train_count > count) {
        return -1;
    }

    for (int column = 0; column <= NB_DATA_ENTRIES; column++) {
        double first = column == NB_DATA_ENTRIES ? data[0].result : data[0].value[column];
        normalization->min[column] = first;
        normalization->max[column] = first;

        for (int row = 1; row < train_count; row++) {
            double value = column == NB_DATA_ENTRIES
                ? data[row].result : data[row].value[column];
            if (value < normalization->min[column]) {
                normalization->min[column] = value;
            }
            if (value > normalization->max[column]) {
                normalization->max[column] = value;
            }
        }
    }

    for (int row = 0; row < count; row++) {
        for (int column = 0; column <= NB_DATA_ENTRIES; column++) {
            double *value = column == NB_DATA_ENTRIES ? &data[row].result : &data[row].value[column];
            double range = normalization->max[column] - normalization->min[column];
            *value = range == 0 ? 0 : (*value - normalization->min[column]) / range;
        }
    }

    return 0;
}

int prepare_data(const char *path, Dataset *dataset)
{
    memset(dataset, 0, sizeof *dataset);

    if (read_data_file(path, &dataset->data, &dataset->count) != 0) {
        return -1;
    }

    dataset->train_count = dataset->count * TRAIN_PERCENT / 100;
    dataset->test_count = dataset->count - dataset->train_count;

    if (dataset->train_count == 0 || dataset->test_count == 0) {
        fprintf(stderr, "Pas assez de mesures pour séparer apprentissage et test\n");
        free_dataset(dataset);
        return -1;
    }

    shuffle_data(dataset->data, dataset->count);
    if (normalize_data(dataset->data, dataset->count, dataset->train_count, &dataset->normalization) != 0) {
        free_dataset(dataset);
        return -1;
    }

    dataset->train = dataset->data;
    dataset->test = dataset->data + dataset->train_count;
    
    return 0;
}

void free_dataset(Dataset *dataset)
{
    free(dataset->data);
    memset(dataset, 0, sizeof *dataset);
}
