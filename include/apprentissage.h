#ifndef APPRENTISSAGE_H
#define APPRENTISSAGE_H

#include <stdio.h>
#include "csv.h"
#include "reseau.h"

/* Hyperparametres */
#define NB_EPOQUES 2000
#define ETA 0.01

void propagation_avant(Reseau *r, double *entrees);
void retropropagation(Reseau *r, double *entrees, double cible, double eta);
double calculer_mse(Reseau *r, Data *data, int n);

/* Entrainement multi-epoques : melange le train a chaque epoque
   (shuffle_data de Mathys), ecrit la MSE de chaque epoque dans f_res
   (peut etre NULL) */
void entrainer(Reseau *r, Data *train, int n_train, Data *test, int n_test, FILE *f_res);

/* Auteur : Tim */
FILE *ouvrir_fichier_erreurs(const char *chemin);
void ecrire_erreur_epoque(FILE *f, int epoque, double mse_train, double mse_test);


#endif