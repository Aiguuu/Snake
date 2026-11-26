/*
 * types.c — positions et directions (étape 1).
 */
#include <string.h>

#include "a_faire.h"
#include "types.h"

Position position_voisine(Position p, Direction d)
{
    // Rédéfinit p à la position suivante en fonction de la direction donnée.
    if (d == HAUT) {
        p.y--;
    } else if (d == BAS) {
        p.y++;
    } else if (d == GAUCHE) {
        p.x--;
    } else if (d == DROITE) {
        p.x++;
    }
    return p;
}

int positions_egales(Position a, Position b)
{
    // Vérifie si les deux positions sont identiques (même x et même y).
    // Si les deux positions sont identiques, renvoie 1.
    // a == b ne fonctionne pas car ce sont des structures.
    if (a.x == b.x && a.y == b.y) {
        return 1;
    } else return 0;
}

Direction direction_opposee(Direction d)
{
    // Renvoie la direction opposée à celle donnée.
    // Utile pour empêcher le serpent de se retourner sur lui-même.
    if (d == HAUT) {
        return BAS;
    } else if (d == BAS) {
        return HAUT;
    } else if (d == GAUCHE) {
        return DROITE;
    } else if (d == DROITE) {
        return GAUCHE;
    }
    return d;
}

// Fournie : un exemple de fonction qui renvoie une chaîne CONSTANTE.
// La chaîne vit pendant tout le programme : on peut la renvoyer sans malloc.
const char *direction_nom(Direction d)
{
    switch (d) {
    case HAUT:   return "HAUT";
    case BAS:    return "BAS";
    case GAUCHE: return "GAUCHE";
    case DROITE: return "DROITE";
    }
    return "?";
}

int direction_depuis_nom(const char *nom, Direction *d)
{
    // TODO Étape 1 : à écrire (voir le sujet) ; effacez alors les lignes (void) et A_FAIRE.
    // Indice : On ne compare pas deux chaînes avec == : voir strcmp.
    (void)nom;
    (void)d;
    A_FAIRE(1);
    return 0;
}
