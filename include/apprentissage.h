/* apprentissage.h - Entrainement, evaluation et prediction du reseau
 
 James : propagation_avant, retropropagation, calculer_mse, entrainer
 Tim   : fichiers de resultats, normalisation, evaluer, metriques,
         predire_conso, predire_clavier
 */

#ifndef APPRENTISSAGE_H
#define APPRENTISSAGE_H

#include <stdio.h>
#include "csv.h"
#include "reseau.h"

#define NB_EPOQUES 2000
#define ETA 0.1               
#define DECROISSANCE 0.95     
#define CHEMIN_ERREURS     "resultats/erreurs_epoques.csv"
#define CHEMIN_PREDICTIONS "resultats/predictions_test.csv"

void propagation_avant(Reseau *r, double *entrees);

void retropropagation(Reseau *r, double *entrees, double cible, double eta);

double calculer_mse(Reseau *r, Data *data, int n);

void entrainer(Reseau *r, Data *train, int n_train, Data *test, int n_test, FILE *f_res);

FILE *ouvrir_fichier_erreurs(const char *chemin);

void ecrire_erreur_epoque(FILE *f, int epoque, double mse_train, double mse_test);

typedef struct Metriques {
    double rmse;   /* racine de la moyenne des carres des ecarts */
    double mae;    /* moyenne des ecarts absolus */
    double r2;     /* part de variance expliquee (1 = parfait) */
} Metriques;

double normaliser_valeur(double valeur, int colonne, const Normalization *norm);

double denormaliser_conso(double valeur_norm, const Normalization *norm);

Metriques evaluer(Reseau *r, Data *test, int n, const Normalization *norm);

void afficher_metriques(const Metriques *m);

int ecrire_predictions(const char *chemin, Reseau *r, Data *test, int n, const Normalization *norm);

double predire_conso(Reseau *r, const double brut[NB_DATA_ENTRIES], const Normalization *norm);

int predire_clavier(Reseau *r, const Normalization *norm);

#endif