#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "global.h"
#include "images.h"

SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0, 0, 0};			  // Sort nul

unsigned short COLORS[4] = {COLOR_1, COLOR_2, COLOR_3, COLOR_4}; // Couleurs de l'écran LCD

// Images à afficher sur l'écran LCD (images.h) :
const tImage Sprite0002 = {image_data_Sprite002, 32, 32};
const tImage spacecraft = { image_data_spacecraft, 28, 49};

void init_Historique(SORT *Historique){
	int i;
	for (i = 0; i < Longueur_Historique; i++)
	{
		Historique[i] = SORT_NULL;
	}
}

char SORT_eq(SORT a, SORT b){
	return (a.id == b.id && a.hauteur == b.hauteur && a.position == b.position);
}

void ajout_Historique(char id, char position){
	int i;
	for (i = 0; i < Longueur_Historique; i++)
	{
		if (SORT_eq(Historique[i], SORT_NULL))
		{
			Historique[i].id = id;
			Historique[i].hauteur = 0;
			Historique[i].position = position;
		}
	}
}

char est_dans_ecran(int x, int y){
	return ((x >= 0 && x < 240) && (y >= 0 && y < 320));
}

void dessiner_ligne(unsigned int x, unsigned int y, unsigned int l, unsigned int e, char orientation, unsigned short color){
	int i, j;
	if (orientation == 'v')
	{
		for (j = y; j <= y + l; j++)
		{
			lcd_SetCursor(x, j); // on place le curseur � la bonne position
			rw_data_prepare();
			for (i = 0; i <= e; i++)
			{
				write_data(color); // on trace un point et on passe � la position suivante
			}
		}
	}
	else // orientation='h'
	{
		for (j = y; j <= y + e; j++)
		{
			lcd_SetCursor(x, j); // on place le curseur � la bonne position
			rw_data_prepare();
			for (i = 0; i <= l; i++)
			{
				write_data(color); // on trace un point et on passe � la position suivante
			}
		}
	}
}

void dessiner_rect(unsigned int x, unsigned int y, unsigned int lng, unsigned int lrg, unsigned int e, unsigned short plein, unsigned short e_color, unsigned short bg_color){
	// dessiner fond
	if (plein == 1)
	{
		dessiner_ligne(x, y, lng, lrg, 'h', bg_color);
	}

	// dessiner bordures
	dessiner_ligne(x, y, lng, e, 'h', e_color);
	dessiner_ligne(x + lng - e, y, lrg, e, 'v', e_color);
	dessiner_ligne(x, y + lrg - e, lng, e, 'h', e_color);
	dessiner_ligne(x, y, lrg, e, 'v', e_color);
}

void clean_buffer(){
	int i;
	for (i = 0; i < LCD_WIDTH / 4 * LCD_HEIGHT; i++)
	{
		Frame_buffer[i] = packValues(backgroundColor,backgroundColor,backgroundColor,backgroundColor);
	}
}

//Frame_buffer[((Y + h) * (3 * LCD_WIDTH / 4) + w + X) / 4] |= (color << (6 - ((X + w) % 4) * 2));

void dessiner_sprite(tImage image, int X, int Y){
	int h, w;
	unsigned char var1, var2, var3, var4;
	unsigned int frameIndex;
	unsigned char color;
	int wrappedY;
	int wrappedX;
	for (h = 0; h < image.height; h++){
		for (w = 0; w < image.width; w++){
			//if (est_dans_ecran(X + w, Y + h) == TRUE){
			wrappedX = (X + w) % 240;
			wrappedY = (Y + h) % 320;
				unpackValues(image.data[(w + h * image.width) / 4], &var1, &var2, &var3, &var4);
				frameIndex = (wrappedY * (3 * LCD_WIDTH / 4) + wrappedX) / 4;
				switch (w % 4){
					case 0:
						color = var1;
						break;
					case 1:
						color = var2;
						break;
					case 2:
						color = var3;
						break;
					case 3:
						color = var4;
						break;
				}
				if (color != backgroundColor){
					Frame_buffer[frameIndex] = (Frame_buffer[frameIndex] & ~(0x03 << (6 - (wrappedX % 4) * 2))) | color << (6 - (wrappedX % 4) * 2);
				}
			}
		}
	//}
}


unsigned char packValues(unsigned char val1, unsigned char val2, unsigned char val3, unsigned char val4){
	return (val1 << 6) | (val2 << 4) | (val3 << 2) | val4;
}

void unpackValues(unsigned char packedValue, unsigned char *val1, unsigned char *val2, unsigned char *val3, unsigned char *val4){
	*val1 = (packedValue >> 6) & 0x03; // 0x03 is 00000011 in binary
	*val2 = (packedValue >> 4) & 0x03;
	*val3 = (packedValue >> 2) & 0x03;
	*val4 = packedValue & 0x03;
}

void load_GRAM(){
	int h,w;
	int i;
	unsigned char var1;
	unsigned char var2;
	unsigned char var3;
	unsigned char var4;
	for (h = 0; h < LCD_HEIGHT; h++){
		for (w = 0; w < LCD_WIDTH/4; w++)
		{
			unpackValues(Frame_buffer[w+h*LCD_WIDTH/4],&var1,&var2,&var3,&var4);
			write_data(COLORS[var1]);
			write_data(COLORS[var2]);
			write_data(COLORS[var3]);
			write_data(COLORS[var4]);
		}
	}
}

void dessiner_test(int X, int Y){
	dessiner_sprite(spacecraft,X,Y);
}