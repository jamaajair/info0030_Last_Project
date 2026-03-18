
#include <stdlib.h>
#include <stdio.h>
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <getopt.h>

#include "controleur.h"
#include "modele.h"
#include "vue.h"
G_STATE STATE = PLAYING;

Controleur *ConstructorController(Vue *vue, Modele *modele)
{
    Controleur *controleur = malloc(sizeof(Controleur));
    if (!controleur)
    {
        exit(1);
        return NULL;
    }
    controleur->vue = vue;
    controleur->model = modele;

    return controleur;
}

void *autoplay(Controleur *ctrl)
{
    GtkWidget *img_rouge = gtk_image_new_from_file("image/rouge.gif");
    int col = ctrl->model->nbColonne;
    int lign = ctrl->model->nbLigne;

    // Viictoire verticale
    // for (int i = 0; i < col - 3; i++)
    // {
    //     for (int j = 0; j < lign; j++)
    //     {
    //         if (ctrl->vue->pBoutons[i][j]->couleur == rouge && ctrl->vue->pBoutons[i + 1][j]->couleur == rouge &&
    //             ctrl->vue->pBoutons[i + 2][j]->couleur == rouge && ctrl->vue->pBoutons[i + 3][j]->couleur == blanc)
    //         {
    //             ctrl->vue->ButtonSelectio[j]->place_libre--;
    //             ctrl->vue->pBoutons[i + 3][j]->couleur = rouge;
    //             gtk_button_set_image(GTK_BUTTON(ctrl->vue->pBoutons[i + 3][j]->pBouton), img_rouge);
    //             printf("GOTCHA");
    //             return;
    //         }
    //     }
    // }
    //Gagner verticalement
    for (int i = 0; i < col - 2; i++)
    {
        for (int j = 0; j < lign; j++)
        {
            
            if (ctrl->vue->pBoutons[i][j]->couleur == rouge && ctrl->vue->pBoutons[i + 1][j]->couleur == rouge &&
                ctrl->vue->pBoutons[i][j]->couleur == rouge && ctrl->vue->pBoutons[i - 1][j]->remplis == FALSE)
            {
                printf("FOUND NEAR COMBO FROM [%d, %d], [%d, %d], [%d, %d] WILL ADD TO [%d, %d]\n", i, j, i+1, j, i+2, j, i-1, j);
                //exit(1);
                ctrl->vue->ButtonSelectio[j]->place_libre--;
                ctrl->vue->pBoutons[i - 1][j]->couleur = rouge;
                ctrl->vue->pBoutons[i-1][j]->remplis = TRUE;
                gtk_button_set_image(GTK_BUTTON(ctrl->vue->pBoutons[i -1][j]->pBouton), img_rouge);
                
                return;
            }
        }
    }
   //empecher victoire verticale
    for (int i = 0; i < col - 2; i++)
    {
        for (int j = 0; j < lign; j++)
        {
            
            if (ctrl->vue->pBoutons[i][j]->couleur == jaune && ctrl->vue->pBoutons[i + 1][j]->couleur == jaune &&
                ctrl->vue->pBoutons[i][j]->couleur == jaune && ctrl->vue->pBoutons[i - 1][j]->remplis == FALSE)
            {
                printf("FOUND NEAR COMBO FROM [%d, %d], [%d, %d], [%d, %d] WILL ADD TO [%d, %d]\n", i, j, i+1, j, i+2, j, i-1, j);
                //exit(1);
                ctrl->vue->ButtonSelectio[j]->place_libre--;
                ctrl->vue->pBoutons[i - 1][j]->couleur = rouge;
                ctrl->vue->pBoutons[i-1][j]->remplis = TRUE;
                gtk_button_set_image(GTK_BUTTON(ctrl->vue->pBoutons[i -1][j]->pBouton), img_rouge);
                
                return;
            }
        }
    }

    // //Gagner horizontalement
    //  for (int i = 0; i < lign - 2; i++)
    // {
    //     for (int j = 0; j < col; j++)
    //     {
            
    //         if (ctrl->vue->pBoutons[j][i]->couleur == rouge && ctrl->vue->pBoutons[j][i+1]->couleur == rouge &&
    //             ctrl->vue->pBoutons[j][i+2]->couleur == rouge && (ctrl->vue->pBoutons[j][i+3]->remplis == FALSE ))
    //         {
    //             printf("FOUND NEAR COMBO FROM [%d, %d], [%d, %d], [%d, %d] WILL ADD TO [%d, %d]\n", i, j, i+1, j, i+2, j, i-1, j);
    //             //exit(1);
    //             ctrl->vue->ButtonSelectio[j]->place_libre--;
    //             ctrl->vue->pBoutons[i - 1][j]->couleur = rouge;
    //             ctrl->vue->pBoutons[i-1][j]->remplis = TRUE;
    //             gtk_button_set_image(GTK_BUTTON(ctrl->vue->pBoutons[i -1][j]->pBouton), img_rouge);
                
    //             return;
    //         }
    //     }
    // }
    unsigned int col_rand = rand() % ctrl->model->nbColonne;
   
    if (ctrl->vue->ButtonSelectio[col_rand]->place_libre <= 0)
        return autoplay(ctrl);

    ctrl->vue->ButtonSelectio[col_rand]->place_libre--;
    ctrl->vue->pBoutons[ctrl->vue->ButtonSelectio[col_rand]->place_libre][col_rand]->couleur = rouge;
    gtk_button_set_image(GTK_BUTTON(ctrl->vue->pBoutons[ctrl->vue->ButtonSelectio[col_rand]->place_libre][col_rand]->pBouton), img_rouge);
}

void *putpiece(GtkWidget *pBouton, gpointer data)
{
    if (STATE != PLAYING)
    {
        return;
    }

    GtkWidget *img_jaune = gtk_image_new_from_file("image/jaune.gif");
    // gtkWidget * image_rouge;
    Controleur *ctrl = (Controleur *)data;
    int nbCols = ctrl->model->nbColonne;
    int fullcols = 0;

    for (int i = 0; i < nbCols; i++)
    {
        if (ctrl->vue->ButtonSelectio[i]->place_libre == 0)
        {
            fullcols++;
        }
    }
    if (fullcols >= nbCols - 1)
    {

        return;
    }

    for (int i = 0; i < nbCols; i++)
    {
        if (ctrl->vue->ButtonSelectio[i]->waiting == TRUE)
        {
            ctrl->vue->pBoutons[ctrl->vue->ButtonSelectio[i]->place_libre][i]->couleur = jaune;
            ctrl->vue->pBoutons[ctrl->vue->ButtonSelectio[i]->place_libre][i]->remplis =  TRUE;
            ctrl->vue->ButtonSelectio[i]->waiting = FALSE;
            ctrl->model->tableauChoix[i]++;
            //printf("piece put at pos (%d, %d)\t",ctrl->vue->ButtonSelectio[i]->place_libre, i );
            gtk_button_set_image(GTK_BUTTON(ctrl->vue->pBoutons[ctrl->vue->ButtonSelectio[i]->place_libre][i]->pBouton), img_jaune);
            ctrl->model->coups_necessaires++;
            if (wincondition(jaune, ctrl))
            {
                GtkWidget *pop = creer_popupWin("LE JAUNE GAGNE");
                // il faut invoquer le modele pour mis a jour le score
                /*=========>  */ mis_a_jour_score(ctrl->model, ctrl->model->joueur_actuel);

                afficher_playerlist(ctrl->model);
                gtk_widget_show_all(pop);
                STATE = DONE;
                return;
            }
            autoplay(ctrl);
            if (wincondition(rouge, ctrl))
            {
                GtkWidget *pop = creer_popupWin("LE ROUGE GAGNE");
                gtk_widget_show_all(pop);
                STATE = DONE;
                return;
            }
            break;
        }
    }
}

void *incr_select(GtkWidget *pBouton, gpointer data)
{
    BoutonSelect *bts = (BoutonSelect *)data;
    if (bts->place_libre > 0)
    {
        bts->place_libre--;
        bts->waiting = TRUE;
    }
}

gboolean wincondition(Couleur *couleur, Controleur *ctrl)
{

    int col = ctrl->model->nbColonne;
    int lign = ctrl->model->nbLigne;

    // Verification verticale
    for (int i = 0; i < col - 3; i++)
    {
        for (int j = 0; j < lign; j++)
        {
            if (ctrl->vue->pBoutons[i][j]->couleur == couleur && ctrl->vue->pBoutons[i + 1][j]->couleur == couleur && 
            ctrl->vue->pBoutons[i + 2][j]->couleur == couleur && ctrl->vue->pBoutons[i + 3][j]->couleur == couleur)
            {
                printf("FOUND COMBO AT COL %d from line %d to line %d \n", j, i, i+3);
                return TRUE;
            }
        }
    }
    // verification horizontale
    for (int i = 0; i < lign - 3; i++)
    {
        for (int j = 0; j < col; j++)
        {
            if (ctrl->vue->pBoutons[j][i]->couleur == couleur && ctrl->vue->pBoutons[j][i + 1]->couleur == couleur &&
                ctrl->vue->pBoutons[j][i + 2]->couleur == couleur && ctrl->vue->pBoutons[j][i + 3]->couleur == couleur)
            {
                return TRUE;
            }
        }
    }

    // verification diagonale assendent
    for (int i = 3; i < lign; i++)
    {
        for (int j = 0; j < col - 3; j++)
        {
            if (ctrl->vue->pBoutons[i][j]->couleur == couleur && ctrl->vue->pBoutons[i - 1][j + 1]->couleur == couleur && ctrl->vue->pBoutons[i - 2][j + 2]->couleur == couleur && ctrl->vue->pBoutons[i - 3][j + 3]->couleur == couleur)
            {
                return TRUE;
            }
        }
    }

    // verification diagonal descendent
    for (int i = 3; i < lign; i++)
    {
        for (int j = 3; j < col; j++)
        {
            if (ctrl->vue->pBoutons[i][j]->couleur == couleur && ctrl->vue->pBoutons[i - 1][j - 1]->couleur == couleur && ctrl->vue->pBoutons[i - 2][j - 2]->couleur == couleur && ctrl->vue->pBoutons[i - 3][j - 3]->couleur == couleur)
            {
                return TRUE;
            }
        }
    }

    return FALSE;
}
/* */
void *reset(GtkWidget *pBouton, gpointer data)
{

    Vue *vue = (Vue *)data;
    int ligne = vue->modele->nbLigne;
    int colonnes = vue->modele->nbColonne;

    GdkPixbuf *img_vide[ligne][colonnes];
    for (int i = 0; i < ligne; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {
            img_vide[i][j] = gdk_pixbuf_new_from_file("image/bleu.gif", NULL);
            GdkPixbuf *pb = gdk_pixbuf_scale_simple(img_vide[i][j], 80, 80, GDK_INTERP_NEAREST);
            GtkWidget *img = gtk_image_new_from_pixbuf(pb);
            gtk_button_set_image(GTK_BUTTON(vue->pBoutons[i][j]->pBouton), img);
            vue->pBoutons[i][j]->couleur = blanc;
            vue->ButtonSelectio[i]->place_libre = vue->modele->nbColonne;
            vue->modele->tableauChoix[i] = 0;
            vue->modele->coups_necessaires = 0;
        }
    }

    STATE = PLAYING;
}