#ifndef __MODELE__
#define __MODELE__
/**
 * 
 * \file modele.h
 * \brief Ce module contiens l'interface du modele  pour l'implémentation du jeu puissance 4
 * \author MARZOUK OURO-GOMMA S204743 et Jamaa Jair
 *  \version  1.0
 * \date 7 mai 2022
 */

typedef struct
{
    int score; // le score du joueur
    char *nom; // le nom du joueur
} Joueur;
typedef struct
{
    Joueur *joueur;
    struct Node *next;
} Node;

typedef struct // un cellule de list "scores "  regarde la ligne 23 dans la struct modele
{
    int nb_joueur;
    Node *head;
    Node *tail;
} ListScore;



typedef struct
{
    char *joueur_actuel;      // le joeur actuelle
    int coups_necessaires;    // le nombre de coups nécessaire pour gagner
    char *fscore;             // le chemin vers le fichier qui contient le score
    ListScore *scores;        // list de scores en mode jaune sachant que le rouge est le boot
    int tableauChoix[20];     // La tableau en dessous du plateau
    unsigned short nbLigne;   // nb lignes par defaut
    unsigned short nbColonne; // nb col par defaut
} Modele;
/**
 * \brief Constructeur pour le modele
 * 
 * \param nbLignes Nombre de lignes du jeu
 * \param nbColonnes Nombre de colonnes 
 * \param nom_joeur Nom du joueur au lancement
 * \param fscore le fichier ou storer les scores
 * \return Modele* le modele à été construit
 */
Modele *ModeleConstructor(int nbLignes, int nbColonnes, char *nom_joeur, char *fscore);

// Gestion des listes des joeurs
/**
 * \brief Cree un joueur et alloe de la mémoire
 * 
 * \param score Le score du joueur
 * \param nom le nom du joueur
 * \return Joueur* 
 */
Joueur *creer_joueur(int score, char *nom);
/**
 * \brief Verifie si le joueur est déjà dans la liste
 * 
 * \param nom Le nom du joueur
 * \param ls la liste
 * \return int -1 si le joueur n'est pas présent et  1 sinon
 */
int verifier_existance_joueur(char *nom, ListScore *ls);

ListScore *ajouter(ListScore *ls, Joueur *Joueur);
/**
 * \brief Met à jour la liste de score 
 * 
 * \param modele le modele dans lequel se trouve la liste
 * \param nom_joeur le nom du joueur actuel
 */
void mis_a_jour_score(Modele *modele, char *nom_joeur);
/**
 * \brief affiche la liste de joueur dans le terminal
 * 
 * \param md le modele
 * \return void* la liste à été affichée
 */
void *afficher_playerlist(Modele *md);

#endif