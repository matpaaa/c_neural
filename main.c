#include "include/csv.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Dataset dataset;
    if (prepare_data(DATA_PATH, &dataset) != 0) {
        return EXIT_FAILURE;
    }

    printf("%d mesures valides chargées\n", dataset.count);
    printf("%d pour l'apprentissage, %d pour le test\n", dataset.train_count, dataset.test_count);

    const char *names[] = {
        "TempInt", "TempExt", "Humid", "Luminosite", "Presence", "Conso"
    };
    printf("\n=== Normalisations ===\n\n");
    for (int i = 0; i <= NB_DATA_ENTRIES; i++) {
        printf("%s : min = %.2f, max = %.2f\n", names[i], dataset.normalization.min[i], dataset.normalization.max[i]);
    }

    free_dataset(&dataset);
    return EXIT_SUCCESS;
}
