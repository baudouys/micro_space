#include <stdint.h>

#ifndef AFFICHAGELCD_H
#define AFFICHAGELCD_H

typedef struct
{
    const char *data;
    uint16_t width;
    uint16_t height;
} tImage;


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
void dessiner_joueur(unsigned char pos);
void effacer_joueur(unsigned char X, unsigned char Y);
void dessiner_qqc(tImage img, unsigned int X, unsigned int Y);
void effacer_qqc(tImage img, unsigned int X, unsigned int Y);

#endif