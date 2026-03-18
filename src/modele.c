#include <stdlib.h>
#include <stdio.h>
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <getopt.h>

#include "modele.h"

static void Ajouter_Debut(ListScore *list, Node *node)
{
    if (!list->head)
        list->tail = node;

    node->next = list->head;
    list->head = node;
    list->nb_joueur++;
}
static Modele *load_players_data(Modele *md)
{
    FILE *fscores = fopen("scores.txt", "r");

    md->scores = malloc(sizeof(ListScore));
    md->scores->nb_joueur = 0;

    char nom[255];
    int score;

    while (fscanf(fscores, "%s %d", &nom, &score) != EOF)
    {
        Node *node = malloc(sizeof(node));
        node->joueur = creer_joueur(score, nom);
        printf("AJOUTE A LA LISTE : %s\t", node->joueur->nom);
        Ajouter_Debut(md->scores, node);
    }

    fclose(fscores);

    return md;
}

void *afficher_playerlist(Modele *md)
{
    printf("------Affichage Playerlist -----------\n");
    Node *tmp = md->scores->head;

    while (tmp != NULL && tmp->joueur != NULL)
    {
        printf("Joueur : %s à gagné en %d coups\n", tmp->joueur->nom, tmp->joueur->score);
        tmp = tmp->next;
    }
}

Modele *ModeleConstructor(int nbLignes, int nbColonnes, char *nom_joeur, char *fscore)
{
    Modele *md = malloc(sizeof(Modele));
    if (!md)
    {
        return NULL;
    }
    md->nbColonne = nbColonnes;
    md->nbLigne = nbLignes;
    for (int i = 0; i < nbColonnes; i++)
    {
        md->tableauChoix[i] = 0;
    }
    md->scores = NULL;
    md->fscore = fscore;
    md->joueur_actuel = nom_joeur;
    md->coups_necessaires = 0;

    md = load_players_data(md);

    return md;
}

/* -------  Pour creer un joueur  ---------*/
Joueur *creer_joueur(int score, char *nom)
{
    assert(nom != NULL);

    Joueur *joueur = (Joueur *)malloc(sizeof(Joueur));
    joueur->score = score;
    joueur->nom = nom;

    return joueur;
}

/*----- Pour verifier si un joeur exite deja dans la lmiste des scores si oui on vas pas le créer on dois juste
augmenter son score----------*/

int verifier_existance_joueur(char *nom, ListScore *ls)
{
    Node *l = ls->head;

    while (l != NULL && l->joueur != NULL)
    {

        if (strcmp(nom, l->joueur->nom) == 0)
        {
            return 1;
        }

        l = l->next;
    }
    printf("\n");
    return -1;
}

/*--------- pour ajouter une cellule joueur a une liste de joueur-------*/
// ListScore *ajouter(ListScore *ls, Joueur *joueur)
// {

//     ListScore *l = malloc(sizeof(ListScore));

//     if (verifier_existance_joueur(joueur->nom, ls) == -1)
//     {

//         l->joueur = joueur;
//         l->suivant = NULL;
//     }
//     l->suivant = ls;

//     return l;
// }

/*------ pour changer le score d'un joueur selon son nom, on vas parcourir la liste des
scores si il exite on vas juste augmenter son score sinon on dois le créer------------*/
void mis_a_jour_score(Modele *modele, char *nom_joeur)
{
    printf("nom joueur actuel : %s\n", nom_joeur);

    if (verifier_existance_joueur(nom_joeur, modele->scores) == -1)
    {
        Node *node = malloc(sizeof(node));
        node->joueur = creer_joueur(modele->coups_necessaires, nom_joeur);
        Ajouter_Debut(modele->scores, node);
    }
    else
    {
        ListScore *newlist = malloc(sizeof(ListScore));

        Node *tmp = modele->scores->head;
        while (tmp != NULL)
        {
            if (strcmp(nom_joeur, tmp->joueur->nom) == 0)
            {
                tmp->joueur->score = modele->coups_necessaires;
            }
            Ajouter_Debut(newlist, tmp);
            tmp = tmp->next;
        }
        modele->scores = newlist;
    }

    return;
}
