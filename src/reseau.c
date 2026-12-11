/* reseau.c - Initialisation, activations, sauvegarde et rechargement du modele
 
 James : initialiser_reseau, rand_double, activer, derivee
 Tim   : sauvegarder_modele, charger_modele et leurs fonctions internes
         (nom_activation, ecrire_matrice, lire_matrice)
 */
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../include/reseau.h"

/* Genere un nombre aleatoire entre min et max */
static double rand_double(double min, double max) {
    return min + ((double)rand() / RAND_MAX) * (max - min);
}

/* Poids tires uniformement dans [-limite, limite], avec
   limite = FACTEUR_INIT * sqrt(6 / nb_entrees_de_la_couche) (init. He reduite) */
void initialiser_reseau(Reseau *r, Activation act) {
    int i, j;
    double limite;

    r->act = act;

    /* Poids et biais : Entree (5) -> Cachee 1 (8) */
    limite = FACTEUR_INIT * sqrt(6.0 / N_IN);
    for (i = 0; i < N_IN; i++) {
        for (j = 0; j < N_H1; j++) {
            r->W1[i][j] = rand_double(-limite, limite);
        }
    }
    for (j = 0; j < N_H1; j++) r->b1[j] = BIAIS_CACHE;

    /* Poids et biais : Cachee 1 (8) -> Cachee 2 (4) */
    limite = FACTEUR_INIT * sqrt(6.0 / N_H1);
    for (i = 0; i < N_H1; i++) {
        for (j = 0; j < N_H2; j++) {
            r->W2[i][j] = rand_double(-limite, limite);
        }
    }
    for (j = 0; j < N_H2; j++) r->b2[j] = BIAIS_CACHE;

    /* Poids et biais : Cachee 2 (4) -> Sortie (1) */
    limite = FACTEUR_INIT * sqrt(6.0 / N_H2);
    for (i = 0; i < N_H2; i++) {
        for (j = 0; j < N_OUT; j++) {
            r->W3[i][j] = rand_double(-limite, limite);
        }
    }
    for (j = 0; j < N_OUT; j++) r->b3[j] = 0.0;
}

/* Fonction d'activation selon l'enum (ReLU ou sigmoide) */
double activer(Activation act, double x) {
    if (act == ACT_SIGMOIDE) return 1.0 / (1.0 + exp(-x));
    return x > 0 ? x : 0.0;
}

/* Derivee de l'activation, calculee a partir de la valeur deja activee a */
double derivee(Activation act, double a) {
    if (act == ACT_SIGMOIDE) return a * (1.0 - a);
    return a > 0 ? 1.0 : 0.0;
}

/* Ecrit une matrice (ou un vecteur vu comme 1 x n) : "nom lignes colonnes"
   puis une ligne par rang. v pointe sur le premier element. */
static const char *NOMS_COLONNES[NB_DATA_ENTRIES + 1] = {
    "TempInt", "TempExt", "Humid", "Luminosite", "Presence", "Conso"
};

static const char *nom_activation(Activation act) {
    return act == ACT_SIGMOIDE ? "SIGMOIDE" : "RELU";
}

/* Ecrit une matrice (ou un vecteur vu comme 1 x n) : "nom lignes colonnes"
   puis une ligne par rang. v pointe sur le premier element. */
static void ecrire_matrice(FILE *f, const char *nom, const double *v, int lignes, int colonnes) {
    int i, j;
    fprintf(f, "\n%s %d %d\n", nom, lignes, colonnes);
    for (i = 0; i < lignes; i++) {
        for (j = 0; j < colonnes; j++) {
            fprintf(f, "%.17g%c", v[i * colonnes + j], j == colonnes - 1 ? '\n' : ' ');
        }
    }
}

/* Lit une matrice ecrite par ecrire_matrice et verifie nom et dimensions.
   Retourne 0 si OK, -1 sinon. */
static int lire_matrice(FILE *f, const char *nom, double *v, int lignes, int colonnes) {
    char mot[32];
    int l, c, i;

    if (fscanf(f, "%31s %d %d", mot, &l, &c) != 3 ||
        strcmp(mot, nom) != 0 || l != lignes || c != colonnes) {
        return -1;
    }
    for (i = 0; i < lignes * colonnes; i++) {
        if (fscanf(f, "%lf", &v[i]) != 1) return -1;
    }
    return 0;
}

/* Sauvegarde le modele. Retourne 0 si OK, -1 sinon. */
int sauvegarder_modele(const char *chemin, const Reseau *r, const Normalization *norm, const Hyperparametres *hp) {
    FILE *f = fopen(chemin, "w");
    int i;

    if (f == NULL) {
        perror(chemin);
        return -1;
    }

    fprintf(f, "reseau %d %d %d %d\n", N_IN, N_H1, N_H2, N_OUT);
    fprintf(f, "activation %s\n", nom_activation(r->act));
    fprintf(f, "eta %.17g\n", hp->eta);
    fprintf(f, "epoques %d\n", hp->epoques);
    fprintf(f, "graine %d\n", hp->graine);

    fprintf(f, "\nnormalisation\n");
    for (i = 0; i <= NB_DATA_ENTRIES; i++) {
        fprintf(f, "%s %.17g %.17g\n", NOMS_COLONNES[i], norm->min[i], norm->max[i]);
    }

    /* les matrices C sont contigues en memoire : on les passe comme tableaux plats */
    ecrire_matrice(f, "W1", &r->W1[0][0], N_IN, N_H1);
    ecrire_matrice(f, "b1", r->b1, 1, N_H1);
    ecrire_matrice(f, "W2", &r->W2[0][0], N_H1, N_H2);
    ecrire_matrice(f, "b2", r->b2, 1, N_H2);
    ecrire_matrice(f, "W3", &r->W3[0][0], N_H2, N_OUT);
    ecrire_matrice(f, "b3", r->b3, 1, N_OUT);

    if (ferror(f)) {
        fprintf(stderr, "%s : erreur d'ecriture\n", chemin);
        fclose(f);
        return -1;
    }
    if (fclose(f) != 0) {
        fprintf(stderr, "%s : erreur a la fermeture\n", chemin);
        return -1;
    }
    return 0;
}

/* Recharge un modele. Retourne 0 si OK, -1 si fichier absent ou invalide. */
int charger_modele(const char *chemin, Reseau *r, Normalization *norm, Hyperparametres *hp) {
    FILE *f = fopen(chemin, "r");
    char mot[32], act[32];
    int a, b, c, d, i;

    if (f == NULL) {
        perror(chemin);
        return -1;
    }

    memset(r, 0, sizeof *r);    /* met aussi a zero les activations h1, h2, out */

    /* l'ordre de lecture suit exactement celui de sauvegarder_modele */
    if (fscanf(f, "%31s %d %d %d %d", mot, &a, &b, &c, &d) != 5 || strcmp(mot, "reseau") != 0 || a != N_IN || b != N_H1 || c != N_H2 || d != N_OUT) {
        goto erreur;
    }

    if (fscanf(f, "%31s %31s", mot, act) != 2 || strcmp(mot, "activation") != 0) {
        goto erreur;
    }
    if (strcmp(act, "RELU") == 0) {
        r->act = ACT_RELU;
    } else if (strcmp(act, "SIGMOIDE") == 0) {
        r->act = ACT_SIGMOIDE;
    } else {
        goto erreur;
    }

    if (fscanf(f, "%31s %lf", mot, &hp->eta) != 2 || strcmp(mot, "eta") != 0) goto erreur;
    if (fscanf(f, "%31s %d", mot, &hp->epoques) != 2 || strcmp(mot, "epoques") != 0) goto erreur;
    if (fscanf(f, "%31s %d", mot, &hp->graine) != 2 || strcmp(mot, "graine") != 0) goto erreur;

    if (fscanf(f, "%31s", mot) != 1 || strcmp(mot, "normalisation") != 0) goto erreur;
    for (i = 0; i <= NB_DATA_ENTRIES; i++) {
        if (fscanf(f, "%31s %lf %lf", mot, &norm->min[i], &norm->max[i]) != 3 ||
            strcmp(mot, NOMS_COLONNES[i]) != 0) {
            goto erreur;
        }
    }

    if (lire_matrice(f, "W1", &r->W1[0][0], N_IN, N_H1) != 0 ||
        lire_matrice(f, "b1", r->b1, 1, N_H1) != 0 ||
        lire_matrice(f, "W2", &r->W2[0][0], N_H1, N_H2) != 0 ||
        lire_matrice(f, "b2", r->b2, 1, N_H2) != 0 ||
        lire_matrice(f, "W3", &r->W3[0][0], N_H2, N_OUT) != 0 ||
        lire_matrice(f, "b3", r->b3, 1, N_OUT) != 0) {
        goto erreur;
    }

    fclose(f);
    return 0;

erreur:
    fprintf(stderr, "%s : format de modele invalide\n", chemin);
    fclose(f);
    return -1;
}