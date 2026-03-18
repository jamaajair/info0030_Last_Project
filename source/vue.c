
#include <stdlib.h>
#include <stdio.h>
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <getopt.h>

#include "vue.h"
#include "modele.h"
#include "controleur.h"

#define LONGUEUR_FENETRE 500
#define LARGEUR_FENETRE 500
#define NB_LIGNE_MAX 20
#define NB_COLONNES_MAX 20

Vue *VueConstructor(Modele *modele, GtkWidget *pFenetre, GtkWidget *pTable, GtkWidget *infobar)
{
  Vue *vue = malloc(sizeof(Vue));
  vue->modele = modele;
  vue->pFenetre = pFenetre;
  vue->pTable = pTable;
  vue->infobar = infobar;

  for (int i = 0; i < modele->nbLigne; i++)
  {
    for (int j = 0; j < modele->nbColonne; j++)
    {
      vue->pBoutons[i][j] = malloc(sizeof(Bouton));
      vue->pBoutons[i][j]->pBouton = gtk_button_new();
      vue->pBoutons[i][j]->remplis = FALSE;
      vue->pBoutons[i][j]->couleur = blanc;
    }
  }

  for (int i = 0; i < modele->nbColonne; i++)
  {
    vue->ButtonSelectio[i] = malloc(sizeof(BoutonSelect));
    if (!vue->ButtonSelectio[i])
    {
      printf("couldnt allocate");
      exit(1);
    }
    vue->ButtonSelectio[i]->bouton = gtk_button_new_with_label("*");
    vue->ButtonSelectio[i]->place_libre = modele->nbColonne;
    vue->ButtonSelectio[i]->waiting = FALSE;
    vue->ButtonSelectio[i]->col_nb = i;

  }

  return vue;
}

void create_bouton_grid(Vue *vue)
{


  int ligne = vue->modele->nbLigne;
  int colonnes = vue->modele->nbColonne;


  GtkWidget *pTable1 = gtk_table_new(ligne + 2, colonnes, FALSE);

  gtk_table_attach(GTK_TABLE(pTable1), creer_InfoBar(vue), 0, colonnes, 0, 1, GTK_EXPAND | GTK_FILL, GTK_EXPAND | GTK_FILL, 0, 0);

  GdkPixbuf *img_vide[ligne][colonnes];
  for (int i = 1; i < ligne; i++)
  {
    for (int j = 0; j < colonnes; j++)
    {
      img_vide[i][j] = gdk_pixbuf_new_from_file("image/bleu.gif", NULL);
      GdkPixbuf *pb = gdk_pixbuf_scale_simple(img_vide[i][j], 80, 80, GDK_INTERP_NEAREST);
      GtkWidget *img = gtk_image_new_from_pixbuf(pb);
      gtk_button_set_image(GTK_BUTTON(vue->pBoutons[i][j]->pBouton), img);
      gtk_table_attach(GTK_TABLE(pTable1), vue->pBoutons[i][j]->pBouton, j, j + 1, i, i + 1, GTK_EXPAND | GTK_FILL, GTK_EXPAND | GTK_FILL, 0, 0);
      
    }
  }

  for (int i = 0; i < colonnes; i++)
  {
    // vue->ButtonSelectio[i] = gtk_button_new();
    gtk_table_attach(GTK_TABLE(pTable1), vue->ButtonSelectio[i]->bouton, i, i + 1, ligne, ligne + 1, GTK_EXPAND | GTK_FILL, GTK_EXPAND | GTK_FILL, 0, 0);
    vue->pBoutons[i][0]->remplis = TRUE;
  }

  gtk_container_add(GTK_CONTAINER(vue->pFenetre), GTK_WIDGET(pTable1));

  
}

GtkWidget *creer_fenetre()
{
  GtkWidget *fenetre = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title(GTK_WINDOW(fenetre), "CONNECT 4");
  gtk_window_set_default_size(GTK_WINDOW(fenetre), LONGUEUR_FENETRE, LARGEUR_FENETRE);
  gtk_window_set_position(GTK_WINDOW(fenetre), GTK_WIN_POS_CENTER);

  g_signal_connect(G_OBJECT(fenetre), "destroy", G_CALLBACK(gtk_main_quit), NULL);

  return fenetre;
}

GtkWidget *creer_popup()
{
  GtkWidget *fenetre = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title(GTK_WINDOW(fenetre), "CONNECT 4");
  gtk_window_set_default_size(GTK_WINDOW(fenetre), LONGUEUR_FENETRE, LARGEUR_FENETRE);
  gtk_window_set_position(GTK_WINDOW(fenetre), GTK_WIN_POS_CENTER);

  return fenetre;
}

GtkWidget *creer_InfoBar(Vue *vue)
{

  GtkWidget *barreMenu = gtk_menu_bar_new(); // la barre de menu

  GtkWidget *menuPartie = gtk_menu_new(); // le menu Partie;
  GtkWidget *menuAide = gtk_menu_new();   // le menu Aide;

  // les itmes du menu Partie
  GtkWidget *itemPartie = gtk_menu_item_new_with_label("Partie");
  GtkWidget *itemNouvellePartie = gtk_menu_item_new_with_label("_Nouvelle Partie");
  GtkWidget *itemScore = gtk_menu_item_new_with_label("_Scores");
  GtkWidget *itemQuitter = gtk_menu_item_new_with_label("_Quitter");

  // les items du menu Aide (il y a qu'une seule)
  GtkWidget *itemAide = gtk_menu_item_new_with_label("Aide");
  GtkWidget *itemApropos = gtk_menu_item_new_with_label("_A propos");

  // attacher les items du menu Patie au menu Partie
  gtk_menu_item_set_submenu(GTK_MENU_ITEM(itemPartie), menuPartie);
  gtk_menu_shell_append(GTK_MENU_SHELL(menuPartie), itemNouvellePartie);
  gtk_menu_shell_append(GTK_MENU_SHELL(menuPartie), itemScore);
  gtk_menu_shell_append(GTK_MENU_SHELL(menuPartie), itemQuitter);
  gtk_menu_shell_append(GTK_MENU_SHELL(barreMenu), itemPartie);

  // attacher les items du menu Aide au menu Aide
  gtk_menu_item_set_submenu(GTK_MENU_ITEM(itemAide), menuAide);
  gtk_menu_shell_append(GTK_MENU_SHELL(menuAide), itemApropos);
  gtk_menu_shell_append(GTK_MENU_SHELL(barreMenu), itemAide);

  // les signales
  g_signal_connect(G_OBJECT(itemNouvellePartie), "activate", G_CALLBACK(reset), vue);

  g_signal_connect(G_OBJECT(itemQuitter), "activate", G_CALLBACK(gtk_main_quit), NULL);
  g_signal_connect(G_OBJECT(itemApropos), "activate", G_CALLBACK(afficher_apropos), NULL);
  return barreMenu;
}

void afficher_apropos(GtkWidget *pButton, gpointer data)
{
  GtkWidget *pPopUpApropos = creer_popup();
  gtk_window_set_title(GTK_WINDOW(pPopUpApropos), "A propos");
  gtk_window_set_default_size(GTK_WINDOW(pPopUpApropos), 190, 100);

  GtkWidget *table = gtk_table_new(2, 6, TRUE);
  char *str = "Puissance 4 -- Jamaa JAIR et Ouro-Gomma Marzouk -- Uliege\n -- INFO0030 -- 04/05/2022 ";
  GtkWidget *pLabel1 = gtk_label_new(str);
  GtkWidget *image = gtk_image_new_from_stock(GTK_STOCK_DIALOG_INFO, GTK_ICON_SIZE_DIALOG);
  GtkWidget *valider = gtk_button_new_with_label("OK");
  g_signal_connect(G_OBJECT(valider), "clicked", G_CALLBACK(gtk_main_quit), NULL);
  // g_signal_connect(G_OBJECT(itemNouvellePartie), "clicked", G_CALLBACK(gtk_main_quit), NULL);

  gtk_table_attach(GTK_TABLE(table), image, 0, 1, 0, 2, GTK_EXPAND | GTK_FILL, GTK_EXPAND | GTK_FILL, 0, 0);
  gtk_table_attach(GTK_TABLE(table), pLabel1, 1, 4, 0, 2, GTK_EXPAND | GTK_FILL, GTK_EXPAND | GTK_FILL, 0, 0);
  gtk_table_attach(GTK_TABLE(table), valider, 4, 6, 2, 3, GTK_EXPAND | GTK_FILL, GTK_EXPAND, 0, 0);
  g_signal_connect(G_OBJECT(pPopUpApropos), "destroy", G_CALLBACK(gtk_main_quit), NULL);
  gtk_container_add(GTK_CONTAINER(pPopUpApropos), GTK_WIDGET(table));
  gtk_widget_show_all(pPopUpApropos);
}

/*Un pop win pour dire que un joueur a gangné la partie*/
GtkWidget *creer_popupWin(char *str)
{
  GtkWidget *fenetre = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  gtk_window_set_title(GTK_WINDOW(fenetre), "GAME OVER");
  gtk_window_set_default_size(GTK_WINDOW(fenetre), 350, 90);
  gtk_window_set_position(GTK_WINDOW(fenetre), GTK_WIN_POS_CENTER);
  GtkWidget *plabel = gtk_label_new(str);
  gtk_container_add(GTK_CONTAINER(fenetre), plabel);
  // g_signal_connect(G_OBJECT(fenetre), "destroy", G_CALLBACK(gtk_main_quit), NULL);

  return fenetre;
}