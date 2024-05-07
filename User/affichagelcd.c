#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "global.h"
#include "images.h"

SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0, 0, 0};

const tImage spaceship_withcolors = {image_data_spaceship_withcolors, 32, 32}; // spaceship
const tImage asteroid = {image_data_asteroid, 53, 43};						   // asteroid
const tImage iss_wing_destoyed_v2 = {image_data_iss_wing_destoyed_v2, 55, 44}; // iss_wing_destoyed_v2
const tImage iss_wing_destoyed = {image_data_iss_wing_destoyed, 55, 44};	   // iss_wing_destoyed
const tImage asteroid_v2 = {image_data_asteroid_v2, 30, 23};				   // asteroid_v2

void init_Historique(SORT *Historique)
{
	int i;
	for (i = 0; i < Longueur_Historique; i++)
	{
		Historique[i] = SORT_NULL;
	}
}

char SORT_eq(SORT a, SORT b)
{
	return (a.id == b.id && a.hauteur == b.hauteur && a.position == b.position);
}

void ajout_Historique(char id, char position)
{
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

char est_dans_ecran(int x, int y)
{
	return ((x >= 0 && x < 240) && (y >= 0 && y < 320));
}


void dessiner_ligne(unsigned int x, unsigned int y, unsigned int l, unsigned int e, char orientation, unsigned short color)
{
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

void dessiner_pixel(unsigned int x, unsigned int y, unsigned short color)
{
	if (est_dans_ecran(x, y))
	{
		lcd_SetCursor(x, y); // on place le curseur � la bonne position
		rw_data_prepare(); 
		write_data(color);
	}
}

void dessiner_rect(unsigned int x, unsigned int y, unsigned int lng, unsigned int lrg, unsigned int e, unsigned short plein, unsigned short e_color, unsigned short bg_color)
{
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

void dessiner_qqc(tImage img, unsigned int X, unsigned int Y){
	int i, j;
	for (i = 0; i < img.width; i++)
	{
		for (j = 0; j < img.height; j++)
		{
			unsigned short color;
			switch (img.data[i + j * img.width])
			{
				case 1:
					color = COLOR_1;
					break;
				case 2:
					color = COLOR_2;
					break;
				case 3: 
					color = COLOR_3;
					break;
				case 4:
					color = COLOR_4;
					break;
				case 5:
					color = COLOR_5;
					break;
				case 6:
					color = COLOR_6;
					break;
				case 7:
					color = COLOR_7;
					break;
				case 8:
					color = COLOR_8;
					break;
				case 9:
					color = COLOR_9;
					break;
				case 10:
					color = COLOR_10;
					break;
				case 11:
					color = COLOR_11;
					break;
				case 12:
					color = COLOR_12;
					break;
				case 13:
					color = COLOR_13;
					break;
				case 14:
					color = COLOR_14;
					break;
				case 15:
					color = COLOR_15;
					break;
				case 16:
					color = COLOR_16;
					break;
				case 17:
					color = COLOR_17;
					break;
				case 18:
					color = COLOR_18;
					break;
				case 19:
					color = COLOR_19;
					break;
				case 20:
					color = COLOR_20;
					break;
				case 21:
					color = COLOR_21;
					break;
				case 22:
					color = COLOR_22;
					break;
				case 23:
					color = COLOR_23;
					break;
				case 24:
					color = COLOR_24;
					break;
				case 25:
					color = COLOR_25;
					break;
				case 26:
					color = COLOR_26;
					break;
				case 27:
					color = COLOR_27;
					break;
				case 28:
					color = COLOR_28;
					break;
				case 29:
					color = COLOR_29;
					break;
				case 30:
					color = COLOR_30;
					break;
				case 31:
					color = COLOR_31;
					break;
				case 32:
					color = COLOR_32;
					break;

				default:
					color = COLOR_1; // Pitch Black
					break;
			}
			if (color != COLOR_1){
				dessiner_pixel(X + i, Y + j, color);
			}
		}
	}
}

void effacer_qqc(tImage img, unsigned int X, unsigned int Y){
	int i, j;
	for (i = 0; i < img.width; i++)
	{
		for (j = 0; j < img.height; j++)
		{
			dessiner_pixel(X + i, Y + j, COLOR_1); // Black
		}
	}

}

void dessiner_joueur(unsigned char pos){
	switch (pos)
	{
	case 0 :
		dessiner_qqc(spaceship_withcolors,20, 280);
		break;
	case 1:
		dessiner_qqc(spaceship_withcolors,1*(56+3)+15 , 280);
		break;
	case 2:
		dessiner_qqc(spaceship_withcolors,2 * (56 + 3) + 15 , 280);
		break;
	case 3:
		dessiner_qqc(spaceship_withcolors,3 * (56 + 3) + 15 , 280);
		break;
	default:
		break;
	}
}

void effacer_joueur(unsigned char pos){
	switch(pos)
	{
	case 0 :
		effacer_qqc(spaceship_withcolors,20, 280);
		break;
	case 1:
		effacer_qqc(spaceship_withcolors, 1*(56+3)+15 , 280);
		break;
	case 2:
		effacer_qqc(spaceship_withcolors,2 * (56 + 3) + 15 , 280);
		break;
	case 3:
		effacer_qqc(spaceship_withcolors, 3 * (56 + 3) + 15 , 280);
		break;
	default:
		break;
	}	
}
