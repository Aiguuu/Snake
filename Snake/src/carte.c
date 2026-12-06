/*
 * carte.c — le terrain de jeu (étapes 1 et 2).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "a_faire.h"
#include "carte.h"

Carte *carte_creer(int largeur, int hauteur)
{
    // 1. Dimensions invalides : rien à créer, rien à libérer
    if (largeur <= 0 || hauteur <= 0) {
        return NULL;
    }

    // 2. Premier malloc : la structure elle-même
    Carte *carte = malloc(sizeof(Carte));
    if (carte == NULL) {
        return NULL;   // rien d'autre n'a été alloué, on rend NULL
    }

    // 3. Second malloc : le tableau de cases
    carte->cases = malloc(largeur * hauteur * sizeof(Case)); // on alloue un espace de la taille du tableau de cases.
    if (carte->cases == NULL) {
        free(carte);   // le premier malloc a réussi : il faut le rendre !
        return NULL;
    }

    // 4. Remplir les champs
    carte->largeur = largeur;
    carte->hauteur = hauteur;
    carte->depart.x = 0;
    carte->depart.y = 0;

    // 5. Toutes les cases vides
    for (int i = 0; i < largeur * hauteur; i++) {
        carte->cases[i] = CASE_VIDE;
    }

    return carte;      // on rend l'adresse de la carte créée
}

void carte_liberer(Carte *carte)
{
    free(carte->cases) ;
    free(carte);
    return 0;
}

//SI la coordonnée x de la position est supérieure ou égale à zéro ET inférieure
// à la largeur de la carte ET que la coordonnée y est supérieure ou égale à zéro 
//ET inférieure à la hauteur de la carte, ALORS je renvoie 1. SINON, je renvoie 0.

int carte_contient(const Carte *carte, Position p)
{
    if (p.x >= 0 && p.x < carte->largeur
        && p.y >= 0 && p.y < carte->hauteur)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


Case carte_case(const Carte *carte, Position p)
{
    // TODO Étape 1 : à écrire (voir le sujet) ; effacez alors les lignes (void) et A_FAIRE.
    (void)carte;
    (void)p;
    A_FAIRE(1);
    return CASE_MUR;
}

void carte_modifier(Carte *carte, Position p, Case valeur)
{
    // TODO Étape 1 : à écrire (voir le sujet) ; effacez alors les lignes (void) et A_FAIRE.
    (void)carte;
    (void)p;
    (void)valeur;
    A_FAIRE(1);
}

Carte *carte_charger(const char *chemin)
{
    // TODO Étape 2 : à écrire (voir le sujet) ; effacez alors les lignes (void) et A_FAIRE.
    // Indice : Lire l'en-tête avec fgets puis sscanf ; créer la carte avec
    //          carte_creer ; puis une ligne de fichier par ligne de grille.
    //          Chaque « return NULL » doit d'abord fermer le fichier et
    //          libérer la carte déjà créée.
    (void)chemin;
    A_FAIRE(2);
    return NULL;
}
