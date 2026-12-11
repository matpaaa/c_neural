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

/* Taille des couches : entree, cachee 1, cachee 2, sortie */
#define N_IN 5
#define N_H1 8
#define N_H2 4
#define N_OUT 1

/* Reglages d'initialisation, utilises par initialiser_reseau :
   FACTEUR_INIT reduit l'amplitude des poids de depart (He x 0.5),
   BIAIS_CACHE est le biais de depart des couches cachees. */
#define FACTEUR_INIT 0.5
#define BIAIS_CACHE 0.5

/* Fonction d'activation des couches cachees */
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

    Activation act; /* activation choisie pour les couches cachees */
} Reseau;

void initialiser_reseau(Reseau *r, Activation act);

double activer(Activation act, double x);

double derivee(Activation act, double a); /* a = valeur deja activee */

/* Hyperparametres a conserver avec le modele */
typedef struct Hyperparametres {
    double eta;
    int epoques;
    int graine;
} Hyperparametres;

/* Ecrit dans un fichier texte lisible : architecture, activation,
   hyperparametres, min/max de normalisation, puis une matrice par bloc
   (W1, b1, W2, b2, W3, b3). Les reels sont ecrits avec 17 chiffres
   significatifs pour pouvoir recharger le modele sans perte.
   Retourne 0 si OK, -1 sinon. */
int sauvegarder_modele(const char *chemin, const Reseau *r, const Normalization *norm, const Hyperparametres *hp);

/* BONUS : recharge un modele ecrit par sauvegarder_modele.
   Verifie l'architecture et le format. Retourne 0 si OK, -1 sinon. */
int charger_modele(const char *chemin, Reseau *r, Normalization *norm, Hyperparametres *hp);


#endif