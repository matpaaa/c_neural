/* reseau.h - Structure du reseau 5-8-4-1, activations, sauvegarde du modele
 
 James : structure Reseau, initialisation des poids, fonctions d'activation
         (Reseau, initialiser_reseau, activer, derivee)
 Tim   : sauvegarde et rechargement du modele
         (CHEMIN_POIDS, Hyperparametres, sauvegarder_modele, charger_modele)
 */

#ifndef RESEAU_H
#define RESEAU_H

#include "csv.h"

#define CHEMIN_POIDS "resultats/poids_finaux.txt"

#define N_IN 5
#define N_H1 8
#define N_H2 4
#define N_OUT 1

#define FACTEUR_INIT 0.5
#define BIAIS_CACHE 0.5

typedef enum { ACT_RELU, ACT_SIGMOIDE } Activation;

typedef struct {
    /* Matrices d'adjacence (poids) et biais */
    double W1[N_IN][N_H1];
    double b1[N_H1];
    
    double W2[N_H1][N_H2];
    double b2[N_H2];
    
    double W3[N_H2][N_OUT];
    double b3[N_OUT];
    
    /* Mémorisation des activations pour la rétropropagation */
    double h1[N_H1];
    double h2[N_H2];
    double out[N_OUT];

    Activation act;
} Reseau;

void initialiser_reseau(Reseau *r, Activation act);

double activer(Activation act, double x);

double derivee(Activation act, double a);

typedef struct Hyperparametres {
    double eta;
    int epoques;
    int graine;
} Hyperparametres;

int sauvegarder_modele(const char *chemin, const Reseau *r, const Normalization *norm, const Hyperparametres *hp);

int charger_modele(const char *chemin, Reseau *r, Normalization *norm, Hyperparametres *hp);


#endif