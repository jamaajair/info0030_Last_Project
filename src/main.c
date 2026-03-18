#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <ctype.h>
#include <getopt.h>

#define LONGUEUR_FENETRE 500
#define LARGEUR_FENETRE 500
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h>

#include "modele.h"
#include "vue.h"
#include "controleur.h"

#define COLMIN 7
#define LINEMIN 7
#define COLMAX 14
#define LINEMAX 14

int main(int argc, char *argv[])
{
    char *optstring = ":l:c:n:f:";
    char *colonnes = NULL;
    char *lignes = NULL;
    char *joueur = NULL;
    char *fichierScore = NULL;
    int getopt_val;
    while ((getopt_val = getopt(argc, argv, optstring)) != EOF)
    {
        switch (getopt_val)
        {
        case 'l':
            lignes = optarg;
            // printf("lignes = %s", lignes);
            break;
        case 'c':
            colonnes = optarg;
            // printf("colonnes = %s", colonnes);
            break;
        case 'n':
            joueur = optarg;
            // printf("joueur = %s", joueur);
            break;
        case 'f':
            fichierScore = optarg;
        default:
            printf("Vous avez mal complété la commande\n");
            return -2;
        }
    }
    int colonnes_int;
    if (colonnes != NULL)
    {
        colonnes_int = atoi(colonnes);
    }
    else
    {
        colonnes_int = COLMIN;
    }

    if (colonnes_int < COLMIN || colonnes_int > COLMAX)
    {
        printf("\tNombre de colonnes non supporté\n");
        colonnes_int = COLMIN;
    }

    int lignes_int;
    if (lignes != NULL)
    {
        lignes_int = atoi(lignes);
    }
    else
    {
        lignes_int = LINEMIN;
    }
    if (lignes_int < LINEMIN || lignes_int > LINEMAX)
    {
        printf("\tNombre de lignes non supporté\n");
        lignes_int = LINEMIN;
    }

    if (joueur == NULL)
    {
        joueur = "Anonyme";
    }
    if (fichierScore == NULL)
    {
        fichierScore = "Scores.txt";
    }

    GtkWidget *fenetre;
    GtkWidget *pVBox;
    GtkWidget *pHBox;
    GtkWidget *pTable;
    GtkWidget *Barre_menu;
    char *char_score;

    Modele *md = ModeleConstructor(lignes_int+1, colonnes_int, joueur, fichierScore);

    Vue *vue = VueConstructor(md, fenetre, pTable, Barre_menu);

    Controleur *controleur = ConstructorController(vue, md);

    gtk_init(&argc, &argv);

    vue->pFenetre = creer_fenetre();
    vue->pTable = gtk_table_new(6, 4, TRUE);
    create_bouton_grid(controleur->vue);

    for (int i = 0; i < md->nbColonne; i++)
    {
        g_signal_connect(G_OBJECT(controleur->vue->ButtonSelectio[i]->bouton), "clicked", G_CALLBACK(incr_select), controleur->vue->ButtonSelectio[i]);
        g_signal_connect(G_OBJECT(vue->ButtonSelectio[i]->bouton), "clicked", G_CALLBACK(putpiece), controleur);
    }

    gtk_widget_show_all(vue->pFenetre);

    gtk_main();
}
