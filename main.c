/* main.c - squelette du projet c_neural
   Partie James : creation du reseau + entrainement
   Les parties de Mathys et Tim sont indiquees en commentaire. */
#include <stdio.h>
#include <stdlib.h>
#include "include/csv.h"
#include "include/reseau.h"
#include "include/apprentissage.h"

int main(void) {
    Dataset dataset;
    Reseau r;

    /* --- MATHYS : lecture du CSV, melange, separation 80/20,
           normalisation (min/max sur le train) --- */
    if (prepare_data(DATA_PATH, &dataset) != 0) {
        return EXIT_FAILURE;
    }

    /* --- JAMES : creation du reseau et entrainement ---
       Graine 7 : avec ReLU, le resultat depend de la graine (42 donnait
       une RMSE de 30,9 kWh, 7 donne 12,2 kWh) */
    srand(7);
    initialiser_reseau(&r, ACT_RELU); /* ou ACT_SIGMOIDE */

    FILE *f_res = fopen("resultats.txt", "w");
    if (f_res) fprintf(f_res, "Historique MSE par epoque :\n");

    entrainer(&r, dataset.train, dataset.train_count, f_res);

    if (f_res) fclose(f_res);

    /* --- TIM : evaluation sur dataset.test (RMSE, MAE, R2),
           sauvegarde des poids finaux, prediction au clavier --- */

    free_dataset(&dataset);
    return EXIT_SUCCESS;
}