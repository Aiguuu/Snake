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
    // Sert à créer une carte de dimensions largeur x hauteur, avec toutes les cases vides 
    // et la case de départ en (0, 0).
    // Renvoie NULL si une dimension est <= 0 ou si un malloc échoue,
    // et dans ce cas RIEN ne reste alloué.

    // 1. Dimensions invalides : rien à créer, donc rien à libérer
    if (largeur <= 0 || hauteur <= 0) {
        return NULL;
    }

    // 2. Premier malloc : la structure elle-même
    Carte *carte = malloc(sizeof(Carte));
    if (carte == NULL) { // si malloc échoue, renvoie NULL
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
    if (carte == NULL) {        // ne libère rien si adresse nulle
        return;                 // comme free(NULL) : ne rien faire
    }
    free(carte->cases);         // d'abord le tableau...
    free(carte);                // ...puis la structure
}

int carte_contient(const Carte *carte, Position p) {

    // vaut 1 si p est dans la grille, 0 sinon. 
    // Pratique : les autres fonctions n'ont plus qu'à l'appeler pour traiter les bords.

    if (p.x >= 0 && p.x < carte->largeur // on vérifie si la position en x est entre 0 et la largeur max
        && p.y >= 0 && p.y < carte->hauteur) // idem pour y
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
    // donner l'état de la case à la position (vide ou mur)
    // en fonction de l'adresse d'une carte, pas une copie!
    // et d'une position p, en copie car 8 octets seulement.

    if (carte_contient(carte, p) == 1)
    {
        return carte->cases[p.y * carte->largeur + p.x];
    }
    else
    {
        return CASE_MUR;
    }   
}

void carte_modifier(Carte *carte, Position p, Case valeur)
{
    // modifier la case à la position p, si elle est dans la grille
    if (carte_contient(carte, p)) // == 1 implicite
    {
        carte->cases[p.y * carte->largeur + p.x] = valeur;
    }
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
