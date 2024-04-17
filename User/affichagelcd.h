
/*
Fonction permettant de dessiner un rectangle de coordonnées (x,y)
de longueur lng, de largeur lrg, d'épaisseur de trait de bordure e,
plein ou vide, de couleur de bordure e_color et de fond bg_color
*/

typedef struct
{
    unsigned char hauteur;
    unsigned char position;
    unsigned char id;
} SORT;



void dessiner_rect(
    unsigned int x,
    unsigned int y, 
    unsigned int lng, 
    unsigned int lrg, 
    unsigned int e, 
    unsigned short plein, 
    unsigned short e_color, 
    unsigned short bg_color);

void dessiner_ligne(
    unsigned int x, 
    unsigned int y, 
    unsigned int l, 
    unsigned int e, 
    char orientation, 
    unsigned short color);

void dessiner_pixel(
    unsigned int x, 
    unsigned int y, 
    unsigned short color);

char SORT_eq(SORT a, SORT b);
void ajout_Historique(char id, char position);
void init_Historique(SORT *Historique);
char est_dans_ecran(int x, int y);
void dessiner_joueur(unsigned char position,unsigned char X, unsigned char Y);
void effacer_joueur(unsigned char position,unsigned char X, unsigned char Y);