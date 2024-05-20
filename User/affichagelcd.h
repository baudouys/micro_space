#ifndef AFFICHAGELCD_H
#define AFFICHAGELCD_H

typedef enum {
	NO_SYM, V_SYM, H_SYM} SYM;

char est_dans_ecran(int x, int y);
void effacer_buffer(void);
void charger_GRAM(void);
void dessiner_tile(int X, int Y, int N, SYM S);
void dessiner_tile(int X, int Y, int N, SYM S);
void afficher_tilemap(void);
void dessiner_george(unsigned char pos ,int i);
void dessiner_vaisseau(int X,int Y);
#endif
