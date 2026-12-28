/*
 * serpent.c — le serpent (étape 3).
 */
#include <stdlib.h>

#include "a_faire.h"
#include "serpent.h"

Serpent *serpent_creer(Position tete, int longueur, Direction direction)
{
    if (longueur < 1)
        return NULL;
    Serpent *s = malloc(sizeof *s);
    if (s == NULL)
        return NULL;
    s->capacite = SERPENT_CAPACITE_INITIALE;
    s->corps = malloc((size_t)s->capacite * sizeof(Position));
    if (s->corps == NULL) {
        free(s);
        return NULL;
    }
    s->longueur = 0;
    s->direction = direction;
    s->derniere = direction;

    // On construit le corps en partant de la tête vers l'arrière.
    Position p = tete;
    for (int i = 0; i < longueur; i++) {
        if (!serpent_ajouter_queue(s, p)) {
            serpent_liberer(s);
            return NULL;
        }
        if (i < longueur - 1)
            p = position_voisine(p, direction_opposee(direction));
    }
    return s;
}

void serpent_liberer(Serpent *s)
{
    if (s != NULL) {
        free(s->corps);
        free(s);
    }
}

int serpent_ajouter_queue(Serpent *s, Position p)
{
    if (s->longueur == s->capacite) {
        if (s->capacite > INT_MAX / 2)
            return 0;
        int nouvelle_capacite = 2 * s->capacite;
        if ((size_t)nouvelle_capacite > SIZE_MAX / sizeof(Position))
            return 0;
        // Variable temporaire pour garder l'ancien tableau si realloc échoue.
        Position *nouveau = realloc(s->corps,
                                   (size_t)nouvelle_capacite * sizeof(Position));
        if (nouveau == NULL)
            return 0;
        s->corps = nouveau;
        s->capacite = nouvelle_capacite;
    }
    s->corps[s->longueur] = p;
    s->longueur++;
    return 1;
}

Position serpent_tete(const Serpent *s)
{
    return s->corps[0];
}

int serpent_contient(const Serpent *s, Position p)
{
    for (int i = 0; i < s->longueur; i++) {
        if (positions_egales(s->corps[i], p))
            return 1;
    }
    return 0;
}

int serpent_changer_direction(Serpent *s, Direction d)
{
    // On compare au dernier PAS, pas à la dernière touche pressée.
    if (d == direction_opposee(s->derniere))
        return 0;
    s->direction = d;
    return 1;
}

Position serpent_prochaine_tete(const Serpent *s)
{
    return position_voisine(serpent_tete(s), s->direction);
}

int serpent_avancer(Serpent *s, int grandir)
{
    Position prochaine = serpent_prochaine_tete(s);
    if (grandir) {
        Position queue = s->corps[s->longueur - 1];
        if (!serpent_ajouter_queue(s, queue))
            return 0;
    }
    // Décalage de la queue vers la tête pour ne pas écraser les positions.
    for (int i = s->longueur - 1; i > 0; i--)
        s->corps[i] = s->corps[i - 1];
    s->corps[0] = prochaine;
    s->derniere = s->direction;
    return 1;
}
