/*
 * partie.c — une partie de Serpent (étapes 4 et 5).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "a_faire.h"
#include "alea.h"
#include "partie.h"

// Étape 4 — charge la carte, crée le serpent sur la case de départ tourné
// vers la DROITE, range la graine et place la première pomme.
// Renvoie NULL (sans fuite) si le chemin est trop long, si la carte ne
// charge pas, ou si une case du serpent n'est pas vide.
Partie *partie_creer(const char *chemin_carte, unsigned graine)
{
    Partie *p = malloc(sizeof(Partie));
    if (p == NULL) {
        return NULL;
    }
    // MOTIF CLÉ : membres à NULL dès le malloc. En cas d'erreur, UN SEUL
    // appel à partie_liberer nettoie tout, même ce qui n'a pas encore été
    // créé (carte_liberer(NULL) et serpent_liberer(NULL) ne font rien).
    p->carte = NULL;
    p->serpent = NULL;

    // Le chemin doit tenir dans chemin_carte (255 caractères + '\0').
    if (strlen(chemin_carte) >= CHEMIN_MAX) {
        partie_liberer(p);
        return NULL;
    }

    p->carte = carte_charger(chemin_carte);
    if (p->carte == NULL) {         // fichier absent ou mal formé
        partie_liberer(p);
        return NULL;
    }

    // Tête sur le depart de la carte, corps étendu vers la GAUCHE
    // (direction opposée), soit 3 cases vers DROITE au premier pas.
    p->serpent = serpent_creer(p->carte->depart, LONGUEUR_INITIALE, DROITE);
    if (p->serpent == NULL) {
        partie_liberer(p);
        return NULL;
    }

    // Chaque case du serpent doit être une case VIDE de la carte.
    // Un @ collé au mur de gauche mettrait la queue dans le mur :
    // carte_case renvoie CASE_MUR, y compris pour une case hors grille.
    for (int i = 0; i < p->serpent->longueur; i++) {
        if (carte_case(p->carte, p->serpent->corps[i]) != CASE_VIDE) {
            partie_liberer(p);
            return NULL;
        }
    }

    p->score = 0;
    p->pommes = 0;
    p->etat = PARTIE_EN_COURS;
    p->graine = graine;             // le hasard reproductible part d'ici
    snprintf(p->chemin_carte, CHEMIN_MAX, "%s", chemin_carte);

    partie_placer_pomme(p);         // la première pomme
    return p;
}

// Libère tout ce que la partie possède : le serpent, la carte, puis la
// structure elle-même. Accepte NULL, et ses membres peuvent être NULL
// (utile pendant partie_creer et dans partie_reprendre à l'étape 5).
void partie_liberer(Partie *p)
{
    if (p == NULL) {
        return;
    }
    serpent_liberer(p->serpent);
    carte_liberer(p->carte);
    free(p);
}

// 1 si pos est praticable : pas un mur, pas hors carte, pas sous le serpent.
// carte_case renvoie CASE_MUR pour une case hors grille : un seul test
// suffit à couvrir « mur ou dehors ».
int partie_case_libre(const Partie *p, Position pos)
{
    return carte_case(p->carte, pos) == CASE_VIDE
        && !serpent_contient(p->serpent, pos);
}

// Place la pomme sur la k-ième case libre, avec k tiré par le générateur
// reproductible. La règle du sujet est EXACTE (les tests la vérifient) :
// parcours ligne par ligne, de gauche à droite, cases numérotées de 0.
int partie_placer_pomme(Partie *p)
{
    // 1er parcours : compter les cases libres L.
    int libres = 0;
    for (int y = 0; y < p->carte->hauteur; y++) {
        for (int x = 0; x < p->carte->largeur; x++) {
            Position pos = {x, y};
            if (partie_case_libre(p, pos)) {
                libres++;
            }
        }
    }
    if (libres == 0) {
        return 0;                   // plus aucune place : la partie sera gagnée
    }

    // Tire k dans [0, L-1]. alea_suivant met à jour p->graine en passant
    // par son adresse : même suite de nombres sur Windows, Linux et macOS
    // (contrairement à rand()), d'où des tests prévisibles.
    int k = (int)(alea_suivant(&p->graine) % (unsigned)libres);

    // 2e parcours : s'arrêter sur la k-ième case libre.
    for (int y = 0; y < p->carte->hauteur; y++) {
        for (int x = 0; x < p->carte->largeur; x++) {
            Position pos = {x, y};
            if (partie_case_libre(p, pos)) {
                if (k == 0) {
                    p->pomme = pos;
                    return 1;
                }
                k--;
            }
        }
    }
    return 0;                       // inatteignable, mais exigé par le compilateur
}

// Un pas de jeu. L'ORDRE des règles est celui du sujet, il compte :
// mur d'abord, corps ensuite, et l'exception de la queue à la fin.
void partie_etape(Partie *p)
{
    // 1. Partie finie (perdue ou gagnée) : plus rien ne bouge.
    if (p->etat != PARTIE_EN_COURS) {
        return;
    }

    // 2. La case où la tête ARRIVERAIT, et mange-t-elle la pomme ?
    //    À calculer AVANT de bouger : après avancer, tout a changé.
    Position suivante = serpent_prochaine_tete(p->serpent);
    int mange = positions_egales(suivante, p->pomme);

    // 3. Mur (ou hors carte) : perdu, le serpent NE BOUGE PAS.
    if (carte_case(p->carte, suivante) == CASE_MUR) {
        p->etat = PARTIE_PERDUE;
        return;
    }

    // 4. Corps du serpent : perdu, SAUF si c'est la case de la queue et
    //    que le serpent ne mange pas. La queue quitte sa case pendant ce
    //    même pas (elle n'avance que si on ne grandit pas), donc la case
    //    sera libre quand la tête y arrivera.
    Position queue = p->serpent->corps[p->serpent->longueur - 1];
    if (serpent_contient(p->serpent, suivante)
        && !(positions_egales(suivante, queue) && !mange)) {
        p->etat = PARTIE_PERDUE;
        return;
    }

    // 5. Le pas : le serpent avance, en grandissant s'il mange.
    serpent_avancer(p->serpent, mange);

    // 6. S'il a mangé : points, compteur, nouvelle pomme. S'il n'y a plus
    //    aucune case libre pour la poser, la partie est GAGNÉE.
    if (mange) {
        p->score += POINTS_PAR_POMME;
        p->pommes++;
        if (!partie_placer_pomme(p)) {
            p->etat = PARTIE_GAGNEE;
        }
    }
}

// Délai entre deux pas : 150 ms au départ, 5 ms de moins par pomme mangée,
// sans jamais descendre sous 60 ms (sinon le jeu devient injouable).
int partie_delai_ms(const Partie *p)
{
    int delai = DELAI_INITIAL_MS - 5 * p->pommes;
    if (delai < DELAI_MINIMUM_MS) {
        delai = DELAI_MINIMUM_MS;
    }
    return delai;
}

// Étape 5 — écrit la partie dans un fichier texte
// (les tests le comparent caractère par caractère) :
//     SERPENT / carte / score / pommes / graine / direction / pomme /
//     longueur / puis une ligne « x y » par case, de la TÊTE à la QUEUE.
// Renvoie 1, ou 0 si le fichier ne peut pas être ouvert.
int partie_sauvegarder(const Partie *p, const char *chemin)
{
    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        return 0;
    }

    // direction est la direction DEMANDÉE (s->direction), écrite avec la
    // fonction fournie direction_nom : texte lisible et relisible.
    fprintf(f, "SERPENT\n");
    fprintf(f, "carte %s\n", p->chemin_carte);
    fprintf(f, "score %d\n", p->score);
    fprintf(f, "pommes %d\n", p->pommes);
    fprintf(f, "graine %u\n", p->graine);
    fprintf(f, "direction %s\n", direction_nom(p->serpent->direction));
    fprintf(f, "pomme %d %d\n", p->pomme.x, p->pomme.y);
    fprintf(f, "longueur %d\n", p->serpent->longueur);
    for (int i = 0; i < p->serpent->longueur; i++) {
        fprintf(f, "%d %d\n", p->serpent->corps[i].x, p->serpent->corps[i].y);
    }

    fclose(f);
    return 1;
}

// Aide (static) : lit une ligne entière et retire le '\n' posé par fgets,
// ainsi que le '\r' des fichiers Windows. Renvoie 1, ou 0 en fin de fichier.
static int lire_ligne(FILE *f, char *ligne, size_t taille)
{
    if (fgets(ligne, (int)taille, f) == NULL) {
        return 0;
    }
    ligne[strcspn(ligne, "\r\n")] = '\0';
    return 1;
}

// Étape 5 — recrée une partie depuis un fichier de sauvegarde. Le fichier
// a pu être abîmé ou modifié à la main : on vérifie TOUT, et on renvoie
// NULL (fichier refermé, rien qui fuite) au premier doute.
Partie *partie_reprendre(const char *chemin)
{
    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        return NULL;
    }

    // Lire et valider TOUT l'en-tête (8 lignes)
    // AVANT de créer quoi que ce soit. En cas d'erreur ici, il n'y a
    // encore rien à libérer : juste le fichier à fermer.
    char ligne[512];
    char chemin_lu[CHEMIN_MAX];
    char nom_direction[32];
    Direction direction = DROITE;
    Position pomme = {0, 0};
    int score = 0, pommes = 0, longueur = 0;
    unsigned graine = 0;
    int ok = 1;

    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && strcmp(ligne, "SERPENT") == 0;             // 1re ligne exacte
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "carte %255s", chemin_lu) == 1;
    // %255s limite la copie à 255 caractères + '\0' : ça tient toujours
    // dans chemin_lu[CHEMIN_MAX], aucune réécriture de mémoire possible.
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "score %d", &score) == 1 && score >= 0;
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "pommes %d", &pommes) == 1 && pommes >= 0;
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "graine %u", &graine) == 1;
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "direction %31s", nom_direction) == 1
        && direction_depuis_nom(nom_direction, &direction) == 1;
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "pomme %d %d", &pomme.x, &pomme.y) == 2;
    ok = ok && lire_ligne(f, ligne, sizeof ligne)
        && sscanf(ligne, "longueur %d", &longueur) == 1 && longueur >= 1;

    // L'en-tête est bon : on peut maintenant allouer. Motif habituel :
    // membres à NULL, un seul point de nettoyage.
    Partie *p = NULL;
    if (ok) {
        p = malloc(sizeof(Partie));
        if (p != NULL) {
            p->carte = NULL;
            p->serpent = NULL;
        } else {
            ok = 0;
        }
    }

    // La carte se charge-t-elle ? (le chemin vient du fichier, pas de l'appelant)
    if (ok) {
        p->carte = carte_charger(chemin_lu);
        if (p->carte == NULL) {
            ok = 0;
        }
    }

    // Le corps : longueur lignes « x y ». On construit le serpent au fur
    // et à mesure, ce qui permet de vérifier que chaque nouvelle case
    // n'est PAS DÉJÀ occupée (double usage d'une case = fichier truqué).
    for (int i = 0; ok && i < longueur; i++) {
        Position pos = {0, 0};
        ok = lire_ligne(f, ligne, sizeof ligne)
            && sscanf(ligne, "%d %d", &pos.x, &pos.y) == 2;
        if (!ok) {
            break;
        }
        if (carte_case(p->carte, pos) != CASE_VIDE) {
            ok = 0;               // dans un mur, ou hors de la carte
        } else if (i == 0) {
            // La tête : serpent d'une case. serpent_creer met direction
            // ET derniere à la direction lue, comme l'exige le sujet.
            p->serpent = serpent_creer(pos, 1, direction);
            if (p->serpent == NULL) {
                ok = 0;           // échec d'allocation
            }
        } else if (serpent_contient(p->serpent, pos)) {
            ok = 0;               // case déjà occupée par le serpent
        } else if (!serpent_ajouter_queue(p->serpent, pos)) {
            ok = 0;               // échec de realloc
        }
    }

    // La pomme doit être sur une case libre : pas un mur, pas sous le
    // serpent (vérifiable seulement maintenant que le corps est complet).
    if (ok && !partie_case_libre(p, pomme)) {
        ok = 0;
    }

    // Tout est validé : on peut remplir la partie.
    if (ok) {
        p->pomme = pomme;
        p->score = score;
        p->pommes = pommes;
        p->etat = PARTIE_EN_COURS;
        p->graine = graine;
        snprintf(p->chemin_carte, CHEMIN_MAX, "%s", chemin_lu);
    }

    // Sortie unique : fichier TOUJOURS refermé, partie libérée si échec.
    fclose(f);
    if (!ok) {
        partie_liberer(p);        // accepte NULL, et libère carte/serpent partiels
        return NULL;
    }
    return p;
}
