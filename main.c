#include "include/csv.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Data *data;
    int count;

    if (read_data_file(DATA_PATH, &data, &count) != 0) {
        return EXIT_FAILURE;
    }

    shuffle_data(data, count);

    int train_count = count * TRAIN_PERCENT / 100;
    if (train_count == 0 || train_count == count) {
        fprintf(stderr, "Pas assez de mesures pour séparer apprentissage et test\n");
        free(data);
        return EXIT_FAILURE;
    }

    Normalization normalization;
    if (normalize_data(data, count, train_count, &normalization) != 0) {
        free(data);
        return EXIT_FAILURE;
    }

    printf("%d mesures valides chargées\n", count);
    printf("%d pour l'apprentissage, %d pour le test\n", train_count, count - train_count);

    const char *names[] = {
        "TempInt", "TempExt", "Humid", "Luminosite", "Presence", "Conso"
    };
    printf("\n=== Normalisations ===\n\n");
    for (int i = 0; i <= NB_DATA_ENTRIES; i++) {
        printf("%s : min = %.2f, max = %.2f\n",
               names[i], normalization.min[i], normalization.max[i]);
    }

    free(data);
    return EXIT_SUCCESS;
}
