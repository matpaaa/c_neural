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
double calculer_mse(Reseau *r, Echantillon *data, int n);

/* Entrainement multi-epoques : melange le train a chaque epoque,
   ecrit la MSE de chaque epoque dans f_res (peut etre NULL) */
void entrainer(Reseau *r, Echantillon *train, int n_train, FILE *f_res);

/* Fournie par Mathys (melange Fisher-Yates) */
void melanger(Echantillon *d, int n);

#endif