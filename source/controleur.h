
#include "vue.h"

#ifndef __CONTROLEUR__
#define __CONTROLEUR__
#include <gtk/gtk.h>
#include <gdk/gdkkeysyms.h>

#include "modele.h"

#define NBCOLMAX 20
/**
 * 
 * \file controleur.h
 * \brief CE module contiens l'interface du controleur  pour l'implémentation du jeu puissance 4
 * \author MARZOUK OURO-GOMMA S204743 et Jamaa Jair
 *  \version  1.0
 * \date 7 mai 2022
 */
typedef enum
{
  DONE,
  PLAYING,
} G_STATE;

extern G_STATE STATE;

typedef struct
{
  Modele *model;   // pointer sur Vue
  Vue *vue;        // pointer sur la Vue
  GtkWidget *menu; // le menu tout en haut : partie, score , quit...
} Controleur;
/**
 * \brief Constructeur pour le controleur
 *
 * \param vue La vue
 * \param modele Le modèle
 */
Controleur *ConstructorController(Vue *vue, Modele *modele);

void *putpiece(GtkWidget *pBouton, gpointer data);
/**
 * \brief Prépare mentionne le fais que le joueur à décidé ou placer la pièce
 *
 * \param pBouton Le bouton choisi
 * \param data La structure à laquelle le bouton appartiens
 * \return void*
 */
void *incr_select(GtkWidget *pBouton, gpointer data);

/**
 * \brief Fonction booleenne pour savoir si le jeu est terminé non
 *
 * \param couleur La couleur sur laquelle on veut voir la victoire
 * \param ctrl Le controleur
 * \return gboolean retourne vrai si une condition de victoire est remplie, false sinon
 */
gboolean wincondition(Couleur *col, Controleur *ctrl);
/**
 * \brief Fais jouer l'ordinateur
 *
 * \param ctrl le controlleur
 * \return void* L'ordinateur à placé une piece dans le tableau
 */
void *autoplay(Controleur *ctrl);

void *reset(GtkWidget *pBouton, gpointer data);

#endif