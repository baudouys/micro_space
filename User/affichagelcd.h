#include <stdint.h>
#ifndef AFFICHAGELCD_H
#define AFFICHAGELCD_H

typedef enum {
	NO_SYM, V_SYM, H_SYM} SYM;


typedef struct
{
    unsigned char hauteur;
    unsigned char position;
    unsigned char id;
} SORT;



char SORT_eq(SORT a, SORT b);
void ajout_Historique(char id, char position);
void init_Historique(SORT *Historique);
char est_dans_ecran(int x, int y);
void effacer_buffer();
void charger_GRAM();
void dessiner_background();
void dessiner_tile(int X, int Y, int N, SYM S);
void dessiner_test(int X, int Y);
void dessiner_tile(int X, int Y, int N, SYM S);
void afficher_tilemap();
void dessiner_george(int X,int Y,int i);
void dessiner_vaisseau(int X,int Y);
#endif