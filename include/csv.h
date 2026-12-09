/* csv.h - Lecture, melange, separation et normalisation des donnees
 
 Mathys : tout le module donnees (lecture du CSV, filtrage des valeurs,
          melange, separation 80/20, normalisation min/max sur le train)
 */

#ifndef CSV_H
#define CSV_H

#include <float.h>

/* Constantes du module donnees */
#define DATA_PATH "data/energie_batiment.csv"
#define NB_DATA_ENTRIES 5
#define CSV_LINE_CAPACITY 256      /* taille max d'une ligne lue */
#define CSV_INITIAL_CAPACITY 64    /* taille de depart du tableau dynamique */
#define CSV_PRESENCE_COLUMN 4      /* indice de la colonne Presence */
#define CSV_SHUFFLE_SEED 42U       /* graine fixe : separation train/test reproductible */
#define TRAIN_PERCENT 80           /* le reste (20 %) sert au test */

#define CSV_MIN_VALUES {18, -5, 20, 0, 0, 0}
#define CSV_MAX_VALUES {26, 40, 90, 1000, 1, DBL_MAX}

typedef struct Data {
    double value[NB_DATA_ENTRIES];
    double result;
} Data;

/* Tableaux de taille NB_DATA_ENTRIES + 1 : 5 entrees + la colonne Conso */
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

/* min/max calcules sur les train_count premieres lignes uniquement,
   pour ne pas faire fuiter le test dans l'apprentissage */
int normalize_data(Data *data, int count, int train_count, Normalization *normalization);

#endif
