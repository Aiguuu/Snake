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

// Étape 2 — lit une carte dans un fichier texte et la renvoie, ou NULL
// si le fichier est absent ou mal formé (format exact : voir le sujet).
// Méthode : un drapeau ok et UNE SEULE sortie, où l'on ferme toujours le
// fichier et libère la carte déjà créée. Aucune fuite possible.
Carte *carte_charger(const char *chemin)
{
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        return NULL;            // fichier absent : rien d'ouvert, rien à libérer
    }

    Carte *carte = NULL;        // NULL tant que les dimensions ne sont pas sûres
    int ok = 1;                 // drapeau : 0 dès qu'on détecte une erreur
    char ligne[128];
    int largeur = 0, hauteur = 0;

    // --- 1. En-tête : « largeur hauteur » sur la première ligne ---
    if (fgets(ligne, sizeof ligne, f) == NULL
        || sscanf(ligne, "%d %d", &largeur, &hauteur) != 2) {
        ok = 0;                 // fichier vide, ou « cinq cinq » : pas 2 entiers
    }
    if (ok && (largeur < CARTE_LARGEUR_MIN || largeur > CARTE_LARGEUR_MAX
               || hauteur < CARTE_HAUTEUR_MIN || hauteur > CARTE_HAUTEUR_MAX)) {
        ok = 0;                 // dimensions hors bornes (5..60 x 5..40)
    }

    // --- 2. Créer la carte, mais SEULEMENT quand les dimensions sont sûres ---
    if (ok) {
        carte = carte_creer(largeur, hauteur);
        if (carte == NULL) {
            ok = 0;             // échec malloc : carte_liberer(NULL) ne fera rien
        }
    }

    // --- 3. La grille : hauteur lignes d'exactement largeur caractères ---
    int departs = 0;            // compte les '@' : il en faut exactement un
    for (int y = 0; ok && y < hauteur; y++) {
        if (fgets(ligne, sizeof ligne, f) == NULL) {
            ok = 0;             // ligne manquante : fin de fichier trop tôt
        }
        if (ok) {
            // Piège classique du sujet : Windows finit les lignes par \r\n.
            // On coupe au premier \r ou \n : le '\n' posé par fgets ET le
            // '\r' invisible partent d'un coup. strlen mesure alors la ligne
            // réelle, sur Windows comme sur Linux.
            ligne[strcspn(ligne, "\r\n")] = '\0';
            if ((int)strlen(ligne) != largeur) {
                ok = 0;         // ligne trop courte ou trop longue
            }
        }
        for (int x = 0; ok && x < largeur; x++) {
            Position p = {x, y};
            if (ligne[x] == '#') {
                carte_modifier(carte, p, CASE_MUR);
            } else if (ligne[x] == '.') {
                /* case vide : carte_creer l'a déjà mise, rien à faire */
            } else if (ligne[x] == '@') {
                departs++;
                carte->depart = p;  // case vide où commence la tête du serpent
            } else {
                ok = 0;         // caractère inconnu (pas #, . ou @)
            }
        }
    }
    // Les lignes en trop APRÈS la grille sont ignorées : on ne lit plus.

    if (ok && departs != 1) {
        ok = 0;                 // zéro ou deux '@' : le départ doit être unique
    }

    // --- 4. Sortie unique : fermer le fichier quoi qu'il arrive ---
    fclose(f);
    if (!ok) {
        carte_liberer(carte);   // accepte NULL : libère seulement si créée
        return NULL;
    }
    return carte;
}
