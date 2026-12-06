/* main.c - projet c_neural
   Mathys : donnees, James : reseau et entrainement, Tim : evaluation,
   sauvegarde, prediction. */
#include <stdio.h>
#include <stdlib.h>
#include "../include/csv.h"
#include "../include/reseau.h"
#include "../include/apprentissage.h"

int main(void)
{
    Dataset dataset;
    Reseau r;

    /* --- MATHYS : lecture du CSV, melange, separation 80/20,
           normalisation (min/max sur le train) --- */
    if (prepare_data(DATA_PATH, &dataset) != 0) {
        return EXIT_FAILURE;
    }
    printf("%d mesures valides chargees : %d apprentissage, %d test\n",
           dataset.count, dataset.train_count, dataset.test_count);

    /* --- JAMES : creation du reseau et entrainement ---
       Graine 7 : avec ReLU, le resultat depend de la graine */
    srand(7);
    initialiser_reseau(&r, ACT_RELU);

    FILE *f_res = ouvrir_fichier_erreurs("resultats/erreurs_epoques.csv");
if (f_res == NULL) {
    fprintf(stderr, "Attention : historique des erreurs non enregistre\n");
    }
    
    entrainer(&r, dataset.train, dataset.train_count, dataset.test, dataset.test_count, f_res);
    if (f_res != NULL) {
        fclose(f_res);
    }

    /* --- TIM : evaluation sur dataset.test (RMSE, MAE, R2),
           sauvegarde des poids finaux, prediction au clavier --- */
    /* (a ajouter apres la fusion de mes fonctions) */

    free_dataset(&dataset);
    return EXIT_SUCCESS;
}