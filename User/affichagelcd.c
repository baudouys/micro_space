#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "globaldec.h"

SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0, 0, 0};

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

void dessiner_joueur(unsigned char position, unsigned char X, unsigned char Y)
{

	dessiner_pixel(X + 14, Y + 0 , Spaceship_White);
	dessiner_pixel(X + 15, Y + 0 , Spaceship_White);
	dessiner_pixel(X + 16, Y + 0 , Spaceship_White);
	dessiner_pixel(X + 17, Y + 0 , Spaceship_White);

	dessiner_pixel(X + 13, Y + 1, Spaceship_White);
	dessiner_pixel(X + 14, Y + 1, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 1, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 1, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 1, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 1, Spaceship_White);

	dessiner_pixel(X + 13, Y + 2, Spaceship_White);
	dessiner_pixel(X + 14, Y + 2, Spaceship_Red_Pastel);
	dessiner_pixel(X + 15, Y + 2, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 2, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 2, Spaceship_Orange);
	dessiner_pixel(X + 18, Y + 2, Spaceship_White);

	dessiner_pixel(X + 13, Y + 3, Spaceship_White);
	dessiner_pixel(X + 14, Y + 3, Spaceship_Red_Pastel);
	dessiner_pixel(X + 15, Y + 3, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 3, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 3, Spaceship_Orange);
	dessiner_pixel(X + 18, Y + 3, Spaceship_White);

	dessiner_pixel(X + 13, Y + 4, Spaceship_White);
	dessiner_pixel(X + 14, Y + 4, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 4, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 4, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 4, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 4, Spaceship_White);

	dessiner_pixel(X + 12, Y + 5, Spaceship_White);
	dessiner_pixel(X + 13, Y + 5, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 5, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 5, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 5, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 5, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 5, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 5, Spaceship_White);

	dessiner_pixel(X + 12, Y + 6, Spaceship_White);
	dessiner_pixel(X + 13, Y + 6, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 6, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 6, Spaceship_Dark_Blue);
	dessiner_pixel(X + 16, Y + 6, Spaceship_Blue);
	dessiner_pixel(X + 17, Y + 6, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 6, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 6, Spaceship_White);

	dessiner_pixel(X + 12, Y + 7, Spaceship_White);
	dessiner_pixel(X + 13, Y + 7, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 7, Spaceship_Dark_Blue);
	dessiner_pixel(X + 15, Y + 7, Spaceship_Blue);
	dessiner_pixel(X + 16, Y + 7, Spaceship_Cyan);
	dessiner_pixel(X + 17, Y + 7, Spaceship_Blue);
	dessiner_pixel(X + 18, Y + 7, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 7, Spaceship_White);

	dessiner_pixel(X + 12, Y + 8, Spaceship_White);
	dessiner_pixel(X + 13, Y + 8, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 8, Spaceship_Blue);
	dessiner_pixel(X + 15, Y + 8, Spaceship_Blue);
	dessiner_pixel(X + 16, Y + 8, Spaceship_Cyan);
	dessiner_pixel(X + 17, Y + 8, Spaceship_Cyan);
	dessiner_pixel(X + 18, Y + 8, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 8, Spaceship_White);

	dessiner_pixel(X + 11, Y + 9, Spaceship_White);
	dessiner_pixel(X + 12, Y + 9, Spaceship_Violet);
	dessiner_pixel(X + 13, Y + 9, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 9, Spaceship_Blue);
	dessiner_pixel(X + 15, Y + 9, Spaceship_Dark_Blue);
	dessiner_pixel(X + 16, Y + 9, Spaceship_Blue);
	dessiner_pixel(X + 17, Y + 9, Spaceship_Cyan);
	dessiner_pixel(X + 18, Y + 9, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 9, Spaceship_Red_Pastel);
	dessiner_pixel(X + 20, Y + 9, Spaceship_White);

	dessiner_pixel(X + 11, Y + 10, Spaceship_White);
	dessiner_pixel(X + 12, Y + 10, Spaceship_Red_Pastel);
	dessiner_pixel(X + 13, Y + 10, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 10, Spaceship_Dark_Blue);
	dessiner_pixel(X + 15, Y + 10, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 10, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 10, Spaceship_Blue);
	dessiner_pixel(X + 18, Y + 10, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 10, Spaceship_Orange);
	dessiner_pixel(X + 20, Y + 10, Spaceship_White);

	dessiner_pixel(X + 11, Y + 11, Spaceship_White);
	dessiner_pixel(X + 12, Y + 11, Spaceship_Red_Pastel);
	dessiner_pixel(X + 13, Y + 11, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 11, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 11, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 11, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 11, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 11, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 11, Spaceship_Orange);
	dessiner_pixel(X + 20, Y + 11, Spaceship_White);

	dessiner_pixel(X + 11, Y + 12, Spaceship_White);
	dessiner_pixel(X + 12, Y + 12, Spaceship_Red_Pastel);
	dessiner_pixel(X + 13, Y + 12, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 12, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 12, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 12, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 12, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 12, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 12, Spaceship_Orange);
	dessiner_pixel(X + 20, Y + 12, Spaceship_White);

	dessiner_pixel(X + 11, Y + 13, Spaceship_White);
	dessiner_pixel(X + 12, Y + 13, Spaceship_Violet);
	dessiner_pixel(X + 13, Y + 13, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 13, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 13, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 13, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 13, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 13, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 13, Spaceship_Red_Pastel);
	dessiner_pixel(X + 20, Y + 13, Spaceship_White);

	dessiner_pixel(X + 10, Y + 14, Spaceship_White);
	dessiner_pixel(X + 11, Y + 14, Spaceship_White);
	dessiner_pixel(X + 12, Y + 14, Spaceship_Violet);
	dessiner_pixel(X + 13, Y + 14, Spaceship_Red_Pastel);
	dessiner_pixel(X + 14, Y + 14, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 14, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 14, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 14, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 14, Spaceship_Orange);
	dessiner_pixel(X + 19, Y + 14, Spaceship_Red_Pastel);
	dessiner_pixel(X + 20, Y + 14, Spaceship_White);
	dessiner_pixel(X + 21, Y + 14, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 15, Spaceship_White);
	dessiner_pixel(X + 10, Y + 15, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 15, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 15, Spaceship_White);
	dessiner_pixel(X + 13, Y + 15, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 15, Spaceship_Red_Pastel);
	dessiner_pixel(X + 15, Y + 15, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 15, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 15, Spaceship_Orange);
	dessiner_pixel(X + 18, Y + 15, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 15, Spaceship_White);
	dessiner_pixel(X + 20, Y + 15, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 15, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 15, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 16, Spaceship_White);
	dessiner_pixel(X + 10, Y + 16, Spaceship_Violet);
	dessiner_pixel(X + 11, Y + 16, Spaceship_Violet);
	dessiner_pixel(X + 12, Y + 16, Spaceship_White);
	dessiner_pixel(X + 13, Y + 16, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 16, Spaceship_Red_Pastel);
	dessiner_pixel(X + 15, Y + 16, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 16, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 16, Spaceship_Orange);
	dessiner_pixel(X + 18, Y + 16, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 16, Spaceship_White);
	dessiner_pixel(X + 20, Y + 16, Spaceship_Red_Pastel);
	dessiner_pixel(X + 21, Y + 16, Spaceship_Red_Pastel);
	dessiner_pixel(X + 22, Y + 16, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 17, Spaceship_White);
	dessiner_pixel(X + 10, Y + 17, Spaceship_Violet);
	dessiner_pixel(X + 11, Y + 17, Spaceship_Violet);
	dessiner_pixel(X + 12, Y + 17, Spaceship_White);
	dessiner_pixel(X + 13, Y + 17, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 17, Spaceship_Red_Pastel);
	dessiner_pixel(X + 15, Y + 17, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 17, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 17, Spaceship_Orange);
	dessiner_pixel(X + 18, Y + 17, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 17, Spaceship_White);
	dessiner_pixel(X + 20, Y + 17, Spaceship_Red_Pastel);
	dessiner_pixel(X + 21, Y + 17, Spaceship_Red_Pastel);
	dessiner_pixel(X + 22, Y + 17, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 18, Spaceship_White);
	dessiner_pixel(X + 10, Y + 18, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 18, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 18, Spaceship_White);
	dessiner_pixel(X + 13, Y + 18, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 18, Spaceship_Red_Pastel);
	dessiner_pixel(X + 15, Y + 18, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 18, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 18, Spaceship_Orange);
	dessiner_pixel(X + 18, Y + 18, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 18, Spaceship_White);
	dessiner_pixel(X + 20, Y + 18, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 18, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 18, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 19, Spaceship_White);
	dessiner_pixel(X + 10, Y + 19, Spaceship_Violet);
	dessiner_pixel(X + 11, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 19, Spaceship_White);
	dessiner_pixel(X + 13, Y + 19, Spaceship_White);
	dessiner_pixel(X + 14, Y + 19, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 19, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 19, Spaceship_White);
	dessiner_pixel(X + 19, Y + 19, Spaceship_White);
	dessiner_pixel(X + 20, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 22, Y + 19, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 20, Spaceship_White);
	dessiner_pixel(X + 10, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 12, Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 13, Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 20, Spaceship_White);
	dessiner_pixel(X + 15, Y + 20, Spaceship_White);
	dessiner_pixel(X + 16, Y + 20, Spaceship_White);
	dessiner_pixel(X + 17, Y + 20, Spaceship_White);
	dessiner_pixel(X + 18, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 20, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 21, Y + 20, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 20, Spaceship_White);

	dessiner_pixel(X + 9 , Y + 21, Spaceship_White);
	dessiner_pixel(X + 10, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 21, Spaceship_White);
	dessiner_pixel(X + 13, Y + 21, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 21, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 21, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 21, Spaceship_White);
	dessiner_pixel(X + 20, Y + 21, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 21, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 21, Spaceship_White);

	dessiner_pixel(X + 9, Y + 22, Spaceship_White);
	dessiner_pixel(X + 10, Y + 22, Spaceship_Violet);
	dessiner_pixel(X + 11, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 22, Spaceship_White);
	dessiner_pixel(X + 13, Y + 22, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 22, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 22, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 22, Spaceship_White);
	dessiner_pixel(X + 20, Y + 22, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 22, Y + 22, Spaceship_White);

	dessiner_pixel(X + 9, Y + 23, Spaceship_White);
	dessiner_pixel(X + 10, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 12, Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 13, Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 14, Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 19, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 20, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 21, Y + 23, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 23, Spaceship_White);

	dessiner_pixel(X + 9, Y + 24, Spaceship_White);
	dessiner_pixel(X + 10, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 24, Spaceship_White);
	dessiner_pixel(X + 13, Y + 24, Spaceship_White);
	dessiner_pixel(X + 14, Y + 24, Spaceship_Violet);
	dessiner_pixel(X + 15, Y + 24, Spaceship_Violet);
	dessiner_pixel(X + 16, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 17, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 18, Y + 24, Spaceship_White);
	dessiner_pixel(X + 19, Y + 24, Spaceship_White);
	dessiner_pixel(X + 20, Y + 24, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 24, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 24, Spaceship_White);

	dessiner_pixel(X + 9, Y + 25, Spaceship_White);
	dessiner_pixel(X + 10, Y + 25, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 25, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 25, Spaceship_White);
	//--
	dessiner_pixel(X + 14, Y + 25, Spaceship_White);
	dessiner_pixel(X + 15, Y + 25, Spaceship_White);
	dessiner_pixel(X + 16, Y + 25, Spaceship_White);
	dessiner_pixel(X + 17, Y + 25, Spaceship_White);
	//--
	dessiner_pixel(X + 19, Y + 25, Spaceship_White);
	dessiner_pixel(X + 20, Y + 25, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 25, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 25, Spaceship_White);

	dessiner_pixel(X + 9, Y + 26, Spaceship_White);
	dessiner_pixel(X + 10, Y + 26, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 26, Spaceship_Violet);
	dessiner_pixel(X + 12, Y + 26, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 19, Y + 26, Spaceship_White);
	dessiner_pixel(X + 20, Y + 26, Spaceship_Red_Pastel);
	dessiner_pixel(X + 21, Y + 26, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 26, Spaceship_White);

	dessiner_pixel(X + 9, Y + 27, Spaceship_White);
	dessiner_pixel(X + 10, Y + 27, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 27, Spaceship_Violet);
	dessiner_pixel(X + 12, Y + 27, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 19, Y + 27, Spaceship_White);
	dessiner_pixel(X + 20, Y + 27, Spaceship_Red_Pastel);
	dessiner_pixel(X + 21, Y + 27, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 27, Spaceship_White);

	dessiner_pixel(X + 9, Y + 28, Spaceship_White);
	dessiner_pixel(X + 10, Y + 28, Spaceship_Red_Pastel);
	dessiner_pixel(X + 11, Y + 28, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 28, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 19, Y + 28, Spaceship_White);
	dessiner_pixel(X + 20, Y + 28, Spaceship_Orange);
	dessiner_pixel(X + 21, Y + 28, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 28, Spaceship_White);

	dessiner_pixel(X + 9, Y + 29, Spaceship_White);
	dessiner_pixel(X + 10, Y + 29, Spaceship_Red_Pastel);
	dessiner_pixel(X + 12, Y + 29, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 20, Y + 29, Spaceship_White);
	dessiner_pixel(X + 21, Y + 29, Spaceship_Orange);
	dessiner_pixel(X + 22, Y + 29, Spaceship_White);

	dessiner_pixel(X + 9, Y + 30, Spaceship_White);
	dessiner_pixel(X + 10, Y + 30, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 21, Y + 30, Spaceship_White);
	dessiner_pixel(X + 22, Y + 30, Spaceship_White);

	dessiner_pixel(X + 9, Y + 31, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 22, Y + 31, Spaceship_White);

	//---Aile gauche ---

	dessiner_pixel(X + 0 , Y + 16, Spaceship_White);

	dessiner_pixel(X + 0 , Y + 17, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 17, Spaceship_White);

	dessiner_pixel(X + 0 , Y + 18, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 18, Spaceship_Violet);
	dessiner_pixel(X + 2, Y + 18, Spaceship_White);
	dessiner_pixel(X + 3, Y + 18, Spaceship_White);
	dessiner_pixel(X + 4, Y + 18, Spaceship_White);
	dessiner_pixel(X + 5, Y + 18, Spaceship_White);
	dessiner_pixel(X + 6, Y + 18, Spaceship_White);
	dessiner_pixel(X + 7, Y + 18, Spaceship_White);
	dessiner_pixel(X + 8, Y + 18, Spaceship_White);

	dessiner_pixel(X + 0 , Y + 19, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 19, Spaceship_Violet);
	dessiner_pixel(X + 2, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 3, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 4, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 5, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 6, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 8, Y + 19, Spaceship_Violet);

	dessiner_pixel(X + 0 , Y + 20, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 2, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 3, Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 4, Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 5, Y + 20, Spaceship_Violet);
	dessiner_pixel(X + 6, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 8, Y + 20, Spaceship_Violet);

	dessiner_pixel(X + 0 , Y + 21, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 21, Spaceship_Violet);
	dessiner_pixel(X + 2, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 3, Y + 21, Spaceship_Violet);
	dessiner_pixel(X + 4, Y + 21, Spaceship_Violet);
	dessiner_pixel(X + 5, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 6, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 8, Y + 21, Spaceship_Violet);

	dessiner_pixel(X + 0 , Y + 22, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 22, Spaceship_Violet);
	dessiner_pixel(X + 2, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 3, Y + 22, Spaceship_Violet);
	dessiner_pixel(X + 4, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 5, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 6, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 8, Y + 22, Spaceship_Violet);

	dessiner_pixel(X + 0, Y + 23, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 2, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 3, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 4, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 5, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 6, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 23, Spaceship_Violet);
	dessiner_pixel(X + 8, Y + 23, Spaceship_Violet);

	dessiner_pixel(X + 0 , Y + 24, Spaceship_White);
	dessiner_pixel(X + 1 , Y + 24, Spaceship_White);
	dessiner_pixel(X + 2, Y + 24, Spaceship_White);
	dessiner_pixel(X + 3, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 4, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 5, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 6, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 24, Spaceship_Violet);
	dessiner_pixel(X + 8, Y + 24, Spaceship_Violet);

	dessiner_pixel(X + 0, Y + 25, Spaceship_White);
	//--
	//--
	dessiner_pixel(X + 3, Y + 25, Spaceship_White);
	dessiner_pixel(X + 4, Y + 25, Spaceship_White);
	dessiner_pixel(X + 5, Y + 25, Spaceship_White);
	dessiner_pixel(X + 6, Y + 25, Spaceship_Red_Pastel);
	dessiner_pixel(X + 7, Y + 25, Spaceship_Violet);
	dessiner_pixel(X + 8, Y + 25, Spaceship_Violet);

	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(X + 6, Y + 26, Spaceship_White);
	dessiner_pixel(X + 7, Y + 26, Spaceship_White);
	dessiner_pixel(X + 8, Y + 26, Spaceship_White);

	//--- Aile droite ---

	dessiner_pixel(X + 31, Y + 16, Spaceship_White);

	dessiner_pixel(X + 30, Y + 17, Spaceship_White);
	dessiner_pixel(X + 31, Y + 17, Spaceship_White);

	dessiner_pixel(X + 23, Y + 18, Spaceship_White);
	dessiner_pixel(X + 24, Y + 18, Spaceship_White);
	dessiner_pixel(X + 25, Y + 18, Spaceship_White);
	dessiner_pixel(X + 26, Y + 18, Spaceship_White);
	dessiner_pixel(X + 27, Y + 18, Spaceship_White);
	dessiner_pixel(X + 28, Y + 18, Spaceship_White);
	dessiner_pixel(X + 29, Y + 18, Spaceship_White);
	dessiner_pixel(X + 30, Y + 18, Spaceship_Red_Pastel);
	dessiner_pixel(X + 31, Y + 18, Spaceship_White);

	dessiner_pixel(X + 23, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 25, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 27, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 28, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 29, Y + 19, Spaceship_Orange);
	dessiner_pixel(X + 30, Y + 19, Spaceship_Red_Pastel);
	dessiner_pixel(X + 31, Y + 19, Spaceship_White);

	dessiner_pixel(X + 23, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 20, Spaceship_Orange);
	dessiner_pixel(X + 25, Y + 20, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 27, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 28, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 29, Y + 20, Spaceship_Orange);
	dessiner_pixel(X + 30, Y + 20, Spaceship_Red_Pastel);
	dessiner_pixel(X + 31, Y + 20, Spaceship_White);

	dessiner_pixel(X + 23, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 21, Spaceship_Orange);
	dessiner_pixel(X + 25, Y + 21, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 21, Spaceship_Orange);
	dessiner_pixel(X + 27, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 28, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 29, Y + 21, Spaceship_Orange);
	dessiner_pixel(X + 30, Y + 21, Spaceship_Red_Pastel);
	dessiner_pixel(X + 31, Y + 21, Spaceship_White);

	dessiner_pixel(X + 23, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 25, Y + 22, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 22, Spaceship_Orange);
	dessiner_pixel(X + 27, Y + 22, Spaceship_Orange);
	dessiner_pixel(X + 28, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 29, Y + 22, Spaceship_Orange);
	dessiner_pixel(X + 30, Y + 22, Spaceship_Red_Pastel);
	dessiner_pixel(X + 31, Y + 22, Spaceship_White);

	dessiner_pixel(X + 23, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 25, Y + 23, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 23, Spaceship_Orange);
	dessiner_pixel(X + 27, Y + 23, Spaceship_Orange);
	dessiner_pixel(X + 28, Y + 23, Spaceship_Orange);
	dessiner_pixel(X + 29, Y + 23, Spaceship_Orange);
	dessiner_pixel(X + 30, Y + 23, Spaceship_Red_Pastel);
	dessiner_pixel(X + 31, Y + 23, Spaceship_White);

	dessiner_pixel(X + 23, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 24, Spaceship_Red_Pastel);
	dessiner_pixel(X + 25, Y + 24, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 24, Spaceship_Orange);
	dessiner_pixel(X + 27, Y + 24, Spaceship_Orange);
	dessiner_pixel(X + 28, Y + 24, Spaceship_Orange);
	dessiner_pixel(X + 29, Y + 24, Spaceship_White);
	dessiner_pixel(X + 30, Y + 24, Spaceship_White);
	dessiner_pixel(X + 31, Y + 24, Spaceship_White);

	dessiner_pixel(X + 23, Y + 25, Spaceship_Red_Pastel);
	dessiner_pixel(X + 24, Y + 25, Spaceship_Red_Pastel);
	dessiner_pixel(X + 25, Y + 25, Spaceship_Orange);
	dessiner_pixel(X + 26, Y + 25, Spaceship_White);
	dessiner_pixel(X + 27, Y + 25, Spaceship_White);
	dessiner_pixel(X + 28, Y + 25, Spaceship_White);
	//--
	//--
	dessiner_pixel(X + 31, Y + 25, Spaceship_White);

	dessiner_pixel(X + 23, Y + 26, Spaceship_White);
	dessiner_pixel(X + 24, Y + 26, Spaceship_White);
	dessiner_pixel(X + 25, Y + 26, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
}

void effacer_joueur(unsigned char position,unsigned char X, unsigned char Y)
{
	dessiner_rect(X,Y,32,32,0,1,Black,Black);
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
	lcd_SetCursor(x, y); // on place le curseur � la bonne position
	rw_data_prepare();
	write_data(color);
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
