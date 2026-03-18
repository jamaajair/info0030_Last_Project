
#ifndef __VUE__
#define __VUE__

#include <stdlib.h>
#include <gtk/gtk.h>
#include "modele.h"
//#include "controleur.h"
/**
 * 
 * \file vue.h
 * \brief CE module contiens l'interface de la Vue pour l'implémentation du jeu puissance 4
 * \author MARZOUK OURO-GOMMA S204743 et Jamaa Jair
 *  \version  1.0
 * \date 7 mai 2022
 */

#define NB_LIGNE_MAX 20
#define NB_COLONNES_MAX 20


typedef enum
{
  blanc,
  rouge,
  jaune
} Couleur;

typedef struct
{
  GtkWidget *pBouton;
  gboolean remplis;       // pour determiner est ce que c le Bouton est deja remplis ou pas
  short unsigned ligne;   // coordonnees du Bouton
  short unsigned colonne; // coordonnees du Bouton
  Couleur couleur;        // Couleur du Bouton est une enumerate
} Bouton;

typedef struct
{
  GtkWidget *bouton;
  int place_libre;
  gboolean waiting;
  int col_nb;
} BoutonSelect;

typedef struct
{
  Modele *modele;                                  // un pointer vers model
  BoutonSelect *ButtonSelectio[NB_COLONNES_MAX];   // tableau du bouttons en bas de la fenetre ou barre de menu
  Bouton *pBoutons[NB_COLONNES_MAX][NB_LIGNE_MAX]; // tableau de boutons statique
  GtkWidget *pFenetre;                             // la fenetre qui va contient le jeu
  GtkWidget *pTable;                               // le tableau qui contient la grille
  GtkWidget *infobar;                              // le bar qui va contient le menu
} Vue;
/**
 * \brief Constructor for Vue
 * 
 * \param modele Le modele
 * \param pFenetre La fenetre de jeu
 * \param pTable la table dans laquelle tout sera storé
 * \param infobar la barre de menu
 * \return Vue* 
 */
Vue *VueConstructor(Modele *modele, GtkWidget *pFenetre, GtkWidget *pTable, GtkWidget *infobar);
/**
 * \brief Create a bouton grid  et retourne un Vbox rempi avec le visuel du jeu
 * 
 * \param vue La vue
 */
void create_bouton_grid(Vue *vue);
/**
 * \brief Cree une fenetre
 * 
 * \return GtkWidget* la fenetre créée
 */
GtkWidget *creer_fenetre();
/**
 * \brief Cree un popup
 * 
 * \return GtkWidget* le popup créé
 */
GtkWidget *creer_popup();

/**
 * \brief Crée l'infobar
 * 
 * \param vue La vue
 * \return GtkWidget* l'infobar créée 
 */
GtkWidget *creer_InfoBar(Vue *vue);
/**
 * \brief Signal pour les options about
 * 
 * \param pButton Le vouton sur lequel il à été cliqué
 * \param data 
 */
void click_menu_option_about(GtkWidget *pButton, gpointer data);
/**
 * \brief Signal pour l'option à propos
 * 
 * \param pButton 
 * \param data 
 */
void afficher_apropos(GtkWidget *pButton, gpointer data);
/**
 * \brief Cree une fenetre popup
 * 
 * \param str Le texte que l'on veut sur le popup
 * \return GtkWidget* 
 */
GtkWidget *creer_popupWin(char *str);
#endif