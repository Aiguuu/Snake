/*
 * scores.c — le tableau des meilleurs scores (étape 6).
 */
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "a_faire.h"
#include "scores.h"

// Étape 6 — 1 si nom a de 1 à 15 caractères (NOM_MAX - 1), tous lettres
// non accentuées, chiffres, '-' ou '_' ; 0 sinon. Un ';' ou un espace
// casserait le format « nom;score » du fichier.
int score_nom_valide(const char *nom)
{
    size_t longueur = strlen(nom);
    if (longueur == 0 || longueur > NOM_MAX - 1) {
        return 0;               // vide, ou 16 caractères et plus
    }
    for (size_t i = 0; i < longueur; i++) {
        unsigned char c = (unsigned char)nom[i];
        if (!isalnum(c) && c != '-' && c != '_') {
            return 0;
        }
    }
    return 1;
}

// Étape 6 — insère (nom, score) dans le tableau trié par score DÉCROISSANT.
// Renvoie le rang obtenu, ou -1 si refus (nom invalide, score < 0, ou
// le score n'entre pas dans un tableau plein).
int scores_inserer(Score tableau[], int *nombre, int max, const char *nom, int score)
{
    // 1. Refus immédiat : nom invalide ou score négatif.
    if (!score_nom_valide(nom) || score < 0) {
        return -1;
    }

    // 2. Chercher le rang : le PREMIER élément dont le score est
    //    STRICTEMENT inférieur. « >= » dans la condition fait qu'à
    //    égalité, le nouveau venu se place APRÈS les anciens.
    int rang = 0;
    while (rang < *nombre && tableau[rang].score >= score) {
        rang++;
    }

    // 3. Si ce rang vaut max, le score n'entre pas (tableau plein, trop faible).
    if (rang == max) {
        return -1;
    }

    // 4. Décaler vers la droite, EN PARTANT DE LA FIN (sinon on écrase
    //    les éléments avant de les copier). Si le tableau était plein,
    //    le dernier élément disparaît : on s'arrête à max - 1, donc
    //    on n'écrit JAMAIS au-delà de tableau[max - 1] (sinon débordement).
    int fin = (*nombre < max) ? *nombre : max - 1;
    for (int i = fin; i > rang; i--) {
        tableau[i] = tableau[i - 1];
    }

    // 5. Écrire le nouveau score au rang trouvé et mettre *nombre à jour.
    //    nom a été validé (15 caractères au plus) : la copie est sûre.
    strcpy(tableau[rang].nom, nom);
    tableau[rang].score = score;
    *nombre = (*nombre < max) ? *nombre + 1 : max;
    return rang;
}

// Étape 6 — lit « nom;score » ligne par ligne, ignore les lignes mal
// formées, et rend un tableau TRIÉ même si le fichier ne l'est pas :
// chaque ligne est confiée à scores_inserer, qui trie et filtre déjà.
// Un fichier absent n'est pas une erreur : 0 score.
int scores_charger(const char *chemin, Score tableau[], int max)
{
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        return 0;               // pas encore de record pour cette carte
    }

    int nombre = 0;
    char ligne[128];
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        // Retire '\n' et '\r' (fichiers Windows) en une ligne.
        ligne[strcspn(ligne, "\r\n")] = '\0';

        // Coupe au premier ';' : le nom est avant, le score après.
        // strchr renvoie l'ADRESSE du ';' (NULL s'il est absent).
        char *separateur = strchr(ligne, ';');
        if (separateur == NULL) {
            continue;           // « mauvaise ligne » : pas de ';'
        }
        *separateur = '\0';     // la ligne devient DEUX chaînes :
        char *nom = ligne;      //   le nom (de ligne à avant le ';')
        char *texte = separateur + 1;  // le score (juste après)

        // Refuse « abc » et « 12x » : %d lit l'entier, %c attrape le
        // caractère suivant SANS sauter les espaces. S'il en reste un,
        // sscanf renvoie 2 et la ligne est jetée.
        int valeur;
        char reste;
        if (sscanf(texte, "%d%c", &valeur, &reste) != 1) {
            continue;
        }
        // nom vide (« ;40 »), caractères interdits, score négatif :
        // scores_inserer refuse et renvoie -1, la ligne est ignorée.
        scores_inserer(tableau, &nombre, max, nom, valeur);
    }

    fclose(f);
    return nombre;
}

// Étape 6 — écrit une ligne « nom;score » par élément, dans l'ordre du
// tableau (donc du meilleur au moins bon). Renvoie 1, ou 0 si erreur.
int scores_sauvegarder(const char *chemin, const Score tableau[], int nombre)
{
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        return 0;
    }
    for (int i = 0; i < nombre; i++) {
        fprintf(f, "%s;%d\n", tableau[i].nom, tableau[i].score);
    }
    fclose(f);
    return 1;
}