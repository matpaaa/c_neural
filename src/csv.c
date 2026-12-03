#include "../include/csv.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_line(FILE *file, char line[CSV_LINE_CAPACITY])
{
    size_t length = 0;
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

    for (size_t field = 0; field <= NB_DATA_ENTRIES; field++) {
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

int read_data_file(const char *path, Data **data, size_t *count)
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
    size_t used = 0;
    size_t capacity = 0;
    size_t line_number = 1;
    int status;

    read_line(file, line);
    while ((status = read_line(file, line)) != 0) {
        Data sample;
        line_number++;

        if (status < 0 || !parse_sample(line, &sample)) {
            fprintf(stderr, "%s, ligne %zu : mesure invalide ignorée\n", path, line_number);
            continue;
        }

        if (used == capacity) {
            if (capacity > SIZE_MAX / sizeof *samples / 2) {
                fprintf(stderr, "%s : trop de mesures\n", path);
                goto failure;
            }
            size_t new_capacity = capacity == 0 ? CSV_INITIAL_CAPACITY : capacity * 2;
            size_t bytes = new_capacity * sizeof *samples;
            Data *resized = samples == NULL ? malloc(bytes) : realloc(samples, bytes);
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

void shuffle_data(Data *data, size_t count)
{
    srand(CSV_SHUFFLE_SEED);
    for (size_t i = count; i > 1; i--) {
        size_t j = rand() % i;
        Data temporary = data[i - 1];
        data[i - 1] = data[j];
        data[j] = temporary;
    }
}
