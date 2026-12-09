/* main.c - projet c_neural
   Mathys : donnees, James : reseau et entrainement, Tim : evaluation,
   sauvegarde, prediction.

   Mathys : preparation des donnees (prepare_data)
   James  : creation du reseau et entrainement (initialiser_reseau, entrainer)
   Tim    : arguments (graine, --predire), evaluation, fichiers de resultats,
            sauvegarde du modele, prediction au clavier

   Usage : ./energie            entraine avec la graine par defaut (la 7)
           ./energie <graine>   entraine avec une autre graine
           ./energie --predire  recharge le modele sauvegarde, sans reentrainer 
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../include/csv.h"
#include "../include/reseau.h"
#include "../include/apprentissage.h"

#define GRAINE 7   /* avec ReLU, le resultat depend de la graine */

/* Convertit le texte en entier entre 0 et 1000000. Retourne 0 si OK, -1 sinon. */
static int lire_graine(const char *texte, int *graine)
{
    char *fin;
    long valeur;

    errno = 0;
    valeur = strtol(texte, &fin, 10);
    if (fin == texte || *fin != '\0' || errno == ERANGE || valeur < 0 || valeur > 1000000) {
        return -1;
    }

    *graine = (int)valeur;

    return 0;
}

int main(int argc, char **argv)
{
    Dataset dataset;
    Reseau r;
    int graine = GRAINE;

     /* --- TIM : lecture des arguments (graine ou mode prediction) --- */
    if (argc > 2) {
        fprintf(stderr, "Usage : %s [graine | --predire]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 2 && strcmp(argv[1], "--predire") == 0) {
        /* Mode prediction : recharge le modele sauvegarde, sans reentrainer */
        Normalization norm;
        Hyperparametres hp;
        if (charger_modele(CHEMIN_POIDS, &r, &norm, &hp) != 0) {
            return EXIT_FAILURE;
        }
        predire_clavier(&r, &norm);
        return EXIT_SUCCESS;
    }
    if (argc == 2 && lire_graine(argv[1], &graine) != 0) {
        fprintf(stderr, "Graine invalide : \"%s\"\n" "Usage : %s [graine | --predire]\n", argv[1], argv[0]);
        return EXIT_FAILURE;
    }

    /* --- MATHYS : lecture du CSV, melange, separation 80/20,
           normalisation (min/max sur le train) --- */
    if (prepare_data(DATA_PATH, &dataset) != 0) {
        return EXIT_FAILURE;
    }

    printf("%d mesures valides chargees : %d apprentissage, %d test\n", dataset.count, dataset.train_count, dataset.test_count);

    /* --- JAMES : creation du reseau et entrainement
    srand apres prepare_data : shuffle_data fixe sa propre graine (42),
    donc la graine choisie ne change que les poids de depart et l'ordre
    des exemples a chaque epoque, pas la separation train/test --- */
    srand((unsigned int)graine);
    initialiser_reseau(&r, ACT_RELU);

    FILE *f_res = ouvrir_fichier_erreurs(CHEMIN_ERREURS);
    if (f_res == NULL) {
        fprintf(stderr, "Attention : historique des erreurs non enregistre\n");
    }
    entrainer(&r, dataset.train, dataset.train_count, dataset.test, dataset.test_count, f_res);

    if (f_res != NULL) {
        fclose(f_res);
    }

    /* --- TIM : evaluation sur dataset.test (RMSE, MAE, R2),
           fichiers de resultats, sauvegarde du modele, prediction au clavier --- */
    Metriques m = evaluer(&r, dataset.test, dataset.test_count, &dataset.normalization);

    afficher_metriques(&m);

    if (ecrire_predictions(CHEMIN_PREDICTIONS, &r, dataset.test, dataset.test_count, &dataset.normalization) != 0) {
        fprintf(stderr, "Echec de l'ecriture des predictions\n");
    }

    /* eta = pas de depart (il decroit pendant l'entrainement) */
    Hyperparametres hp = { ETA, NB_EPOQUES, graine };

    if (sauvegarder_modele(CHEMIN_POIDS, &r, &dataset.normalization, &hp) != 0) {
        fprintf(stderr, "Echec de la sauvegarde du modele\n");
    }

    predire_clavier(&r, &dataset.normalization);

    free_dataset(&dataset);
    return EXIT_SUCCESS;
}