/* main.c - squelette du projet c_neural
   Partie James : creation du reseau + entrainement (appelle entrainer())
   Les parties de Mathys et Tim sont a ajouter aux endroits indiques. */
#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
#include "reseau.h"
#include "apprentissage.h"

int main(void) {
    Echantillon *train = NULL;
    int n_train = 0;
    Reseau r;

    /* --- MATHYS : lire energie_batiment.csv, melanger, separer 80/20,
           normaliser (min/max calcules sur le train uniquement)
           -> remplir train et n_train --- */

    /* --- JAMES : creation du reseau et entrainement --- */
    srand(42);
    initialiser_reseau(&r, ACT_RELU); /* ou ACT_SIGMOIDE */

    FILE *f_res = fopen("resultats.txt", "w");
    if (f_res) fprintf(f_res, "Historique MSE par epoque :\n");

    entrainer(&r, train, n_train, f_res);

    if (f_res) fclose(f_res);

    /* --- TIM : evaluation sur le jeu de test (RMSE, MAE, R2),
           sauvegarde des poids finaux, prediction au clavier --- */

    return 0;
}