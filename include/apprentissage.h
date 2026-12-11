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

/* Hyperparametres */
#define NB_EPOQUES 2000
#define ETA 0.1               /* pas d'apprentissage initial */
#define DECROISSANCE 0.95     /* eta decroit lineairement jusqu'a 5 % de ETA */
#define CHEMIN_ERREURS     "resultats/erreurs_epoques.csv"
#define CHEMIN_PREDICTIONS "resultats/predictions_test.csv"

/* Calcule les activations de chaque couche et la sortie (r->out[0]) */
void propagation_avant(Reseau *r, double *entrees);
/* Corrige poids et biais sur un exemple (cible = conso normalisee attendue) */
void retropropagation(Reseau *r, double *entrees, double cible, double eta);
/* MSE du reseau sur n lignes, en valeurs normalisees */
double calculer_mse(Reseau *r, Data *data, int n);

/* Entrainement multi-epoques : melange le train a chaque epoque, met a jour
   les poids, puis ecrit epoque;mse_train;mse_test dans f_res (peut etre NULL).
   test et n_test servent uniquement a calculer la MSE de test, jamais a
   modifier les poids. */
void entrainer(Reseau *r, Data *train, int n_train, Data *test, int n_test, FILE *f_res);

FILE *ouvrir_fichier_erreurs(const char *chemin);

void ecrire_erreur_epoque(FILE *f, int epoque, double mse_train, double mse_test);

/* Metriques en kWh (apres denormalisation) */
typedef struct Metriques {
    double rmse;   /* racine de la moyenne des carres des ecarts */
    double mae;    /* moyenne des ecarts absolus */
    double r2;     /* part de variance expliquee (1 = parfait) */
} Metriques;

/* Normalise une valeur brute d'une colonne (0..4 = entrees, 5 = Conso)
   avec les min/max de l'apprentissage (meme formule que normalize_data). */
double normaliser_valeur(double valeur, int colonne, const Normalization *norm);

/* Convertit une sortie normalisee du reseau en kWh :
   conso = sortie * (max - min) + min. */
double denormaliser_conso(double valeur_norm, const Normalization *norm);

/* Evalue le reseau sur le jeu de test (valeurs normalisees en entree).
   Predictions et valeurs reelles sont denormalisees avant le calcul.
   Retourne RMSE, MAE (kWh) et R2. Si n <= 0, retourne des zeros. */
Metriques evaluer(Reseau *r, Data *test, int n, const Normalization *norm);

void afficher_metriques(const Metriques *m);

int ecrire_predictions(const char *chemin, Reseau *r, Data *test, int n, const Normalization *norm);

double predire_conso(Reseau *r, const double brut[NB_DATA_ENTRIES], const Normalization *norm);

int predire_clavier(Reseau *r, const Normalization *norm);

#endif