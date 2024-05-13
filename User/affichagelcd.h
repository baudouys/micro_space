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
    unsigned int num; // Number in the tilemap
    unsigned char x;
    unsigned char y;
    unsigned char sym;
} SPRITE;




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
void clean_buffer();
void dessiner_sprite(tImage image, int X, int Y, Bool wrap,char sym);
unsigned char packValues(unsigned char val1, unsigned char val2, unsigned char val3, unsigned char val4);
void unpackValues(unsigned char packedValue, unsigned char *val, char pos);
void load_GRAM();
void dessiner_test(int X, int Y, char sym);
void dessiner_tile(char X, char Y);
#endif