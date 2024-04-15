#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "globaldec.h"


SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0,0,0};	

void init_Historique(SORT * Historique){
	int i;
	for (i = 0; i < Longueur_Historique; i++){
		Historique[i] = SORT_NULL;
	}
}

char SORT_eq(SORT a, SORT b){
	return (a.id == b.id && a.hauteur == b.hauteur && a.position == b.position);
}

void ajout_Historique(char id, char position){
	int i;
	for (i = 0; i < Longueur_Historique; i++){
		if (SORT_eq(Historique[i], SORT_NULL)){
			Historique[i].id = id;
			Historique[i].hauteur = 0;
			Historique[i].position = position;
		}
	}
}



char est_dans_ecran(int x, int y){
	return((x >= 0 && x < 240) && (y >= 0 && y < 320));
}


void dessiner_joueur(unsigned char position){

	dessiner_pixel(22,10,Spaceship_White);
	dessiner_pixel(23,10,Spaceship_White);
	dessiner_pixel(24,10,Spaceship_White);
	dessiner_pixel(25,10,Spaceship_White);

	dessiner_pixel(21,11,Spaceship_White);
	dessiner_pixel(22,11,Spaceship_Violet);
	dessiner_pixel(23,11,Spaceship_Violet);
	dessiner_pixel(24,11,Spaceship_Red_Pastel);
	dessiner_pixel(25,11,Spaceship_Red_Pastel);
	dessiner_pixel(26,11,Spaceship_White);

	dessiner_pixel(21, 12, Spaceship_White);
	dessiner_pixel(22, 12, Spaceship_Red_Pastel);
	dessiner_pixel(23, 12, Spaceship_Violet);
	dessiner_pixel(24, 12, Spaceship_Red_Pastel);
	dessiner_pixel(25, 12, Spaceship_Orange);
	dessiner_pixel(26, 12, Spaceship_White);

	dessiner_pixel(21, 13, Spaceship_White);
	dessiner_pixel(22, 13, Spaceship_Red_Pastel);
	dessiner_pixel(23, 13, Spaceship_Violet);
	dessiner_pixel(24, 13, Spaceship_Red_Pastel);
	dessiner_pixel(25, 13, Spaceship_Orange);
	dessiner_pixel(26, 13, Spaceship_White);

	dessiner_pixel(21, 14, Spaceship_White);
	dessiner_pixel(22, 14, Spaceship_Violet);
	dessiner_pixel(23, 14, Spaceship_Violet);
	dessiner_pixel(24, 14, Spaceship_Red_Pastel);
	dessiner_pixel(25, 14, Spaceship_Red_Pastel);
	dessiner_pixel(26, 14, Spaceship_White);

	dessiner_pixel(20,15,Spaceship_White);
	dessiner_pixel(21, 15, Spaceship_Violet);
	dessiner_pixel(22, 15, Spaceship_Violet);
	dessiner_pixel(23, 15, Spaceship_Violet);
	dessiner_pixel(24, 15, Spaceship_Red_Pastel);
	dessiner_pixel(25, 15, Spaceship_Red_Pastel);
	dessiner_pixel(26, 15, Spaceship_Red_Pastel);
	dessiner_pixel(27, 15, Spaceship_White);

	dessiner_pixel(20, 16, Spaceship_White);
	dessiner_pixel(21, 16, Spaceship_Red_Pastel);
	dessiner_pixel(22, 16, Spaceship_Violet);
	dessiner_pixel(23, 16, Spaceship_Dark_Blue);
	dessiner_pixel(24, 16, Spaceship_Blue);
	dessiner_pixel(25, 16, Spaceship_Red_Pastel);
	dessiner_pixel(26, 16, Spaceship_Orange);
	dessiner_pixel(27, 16, Spaceship_White);

	dessiner_pixel(20, 17, Spaceship_White);
	dessiner_pixel(21, 17, Spaceship_Red_Pastel);
	dessiner_pixel(22, 17, Spaceship_Dark_Blue);
	dessiner_pixel(23, 17, Spaceship_Blue);
	dessiner_pixel(24, 17, Spaceship_Cyan);
	dessiner_pixel(25, 17, Spaceship_Blue);
	dessiner_pixel(26, 17, Spaceship_Orange);
	dessiner_pixel(27, 17, Spaceship_White);

	dessiner_pixel(20, 18, Spaceship_White);
	dessiner_pixel(21, 18, Spaceship_Red_Pastel);
	dessiner_pixel(22, 18, Spaceship_Blue);
	dessiner_pixel(23, 18, Spaceship_Blue);
	dessiner_pixel(24, 18, Spaceship_Cyan);
	dessiner_pixel(25, 18, Spaceship_Cyan);
	dessiner_pixel(26, 18, Spaceship_Orange);
	dessiner_pixel(27, 18, Spaceship_White);

	dessiner_pixel(19,19,Spaceship_White);
	dessiner_pixel(20, 19, Spaceship_Violet);
	dessiner_pixel(21, 19, Spaceship_Red_Pastel);
	dessiner_pixel(22, 19, Spaceship_Blue);
	dessiner_pixel(23, 19, Spaceship_Dark_Blue);
	dessiner_pixel(24, 19, Spaceship_Blue);
	dessiner_pixel(25, 19, Spaceship_Cyan);
	dessiner_pixel(26, 19, Spaceship_Orange);
	dessiner_pixel(27, 19, Spaceship_Red_Pastel);
	dessiner_pixel(28, 19, Spaceship_White);

	dessiner_pixel(19, 20, Spaceship_White);
	dessiner_pixel(20, 20, Spaceship_Red_Pastel);
	dessiner_pixel(21, 20, Spaceship_Red_Pastel);
	dessiner_pixel(22, 20, Spaceship_Dark_Blue);
	dessiner_pixel(23, 20, Spaceship_Violet);
	dessiner_pixel(24, 20, Spaceship_Red_Pastel);
	dessiner_pixel(25, 20, Spaceship_Blue);
	dessiner_pixel(26, 20, Spaceship_Orange);
	dessiner_pixel(27, 20, Spaceship_Orange);
	dessiner_pixel(28, 20, Spaceship_White);

	dessiner_pixel(19, 21, Spaceship_White);
	dessiner_pixel(20, 21, Spaceship_Red_Pastel);
	dessiner_pixel(21, 21, Spaceship_Red_Pastel);
	dessiner_pixel(22, 21, Spaceship_Violet);
	dessiner_pixel(23, 21, Spaceship_Violet);
	dessiner_pixel(24, 21, Spaceship_Red_Pastel);
	dessiner_pixel(25, 21, Spaceship_Red_Pastel);
	dessiner_pixel(26, 21, Spaceship_Orange);
	dessiner_pixel(27, 21, Spaceship_Orange);
	dessiner_pixel(28, 21, Spaceship_White);

	dessiner_pixel(19, 22, Spaceship_White);
	dessiner_pixel(20, 22, Spaceship_Red_Pastel);
	dessiner_pixel(21, 22, Spaceship_Red_Pastel);
	dessiner_pixel(22, 22, Spaceship_Violet);
	dessiner_pixel(23, 22, Spaceship_Violet);
	dessiner_pixel(24, 22, Spaceship_Red_Pastel);
	dessiner_pixel(25, 22, Spaceship_Red_Pastel);
	dessiner_pixel(26, 22, Spaceship_Orange);
	dessiner_pixel(27, 22, Spaceship_Orange);
	dessiner_pixel(28, 22, Spaceship_White);

	dessiner_pixel(19, 23, Spaceship_White);
	dessiner_pixel(20, 23, Spaceship_Violet);
	dessiner_pixel(21, 23, Spaceship_Red_Pastel);
	dessiner_pixel(22, 23, Spaceship_Violet);
	dessiner_pixel(23, 23, Spaceship_Violet);
	dessiner_pixel(24, 23, Spaceship_Red_Pastel);
	dessiner_pixel(25, 23, Spaceship_Red_Pastel);
	dessiner_pixel(26, 23, Spaceship_Orange);
	dessiner_pixel(27, 23, Spaceship_Red_Pastel);
	dessiner_pixel(28, 23, Spaceship_White);

	dessiner_pixel(18, 24, Spaceship_White);
	dessiner_pixel(19, 24, Spaceship_White);
	dessiner_pixel(20, 24, Spaceship_Violet);
	dessiner_pixel(21, 24, Spaceship_Red_Pastel);
	dessiner_pixel(22, 24, Spaceship_Violet);
	dessiner_pixel(23, 24, Spaceship_Violet);
	dessiner_pixel(24, 24, Spaceship_Red_Pastel);
	dessiner_pixel(25, 24, Spaceship_Red_Pastel);
	dessiner_pixel(26, 24, Spaceship_Orange);
	dessiner_pixel(27, 24, Spaceship_Red_Pastel);
	dessiner_pixel(28, 24, Spaceship_White);
	dessiner_pixel(29, 24, Spaceship_White);

	dessiner_pixel(17, 25, Spaceship_White);
	dessiner_pixel(18, 25, Spaceship_Red_Pastel);
	dessiner_pixel(19, 25, Spaceship_Red_Pastel);
	dessiner_pixel(20, 25, Spaceship_White);
	dessiner_pixel(21, 25, Spaceship_Violet);
	dessiner_pixel(22, 25, Spaceship_Red_Pastel);
	dessiner_pixel(23, 25, Spaceship_Violet);
	dessiner_pixel(24, 25, Spaceship_Red_Pastel);
	dessiner_pixel(25, 25, Spaceship_Orange);
	dessiner_pixel(26, 25, Spaceship_Red_Pastel);
	dessiner_pixel(27, 25, Spaceship_White);
	dessiner_pixel(28, 25, Spaceship_Orange);
	dessiner_pixel(29, 25, Spaceship_Orange);
	dessiner_pixel(30, 25, Spaceship_White);

	dessiner_pixel(17, 26, Spaceship_White);
	dessiner_pixel(18, 26, Spaceship_Violet);
	dessiner_pixel(19, 26, Spaceship_Violet);
	dessiner_pixel(20, 26, Spaceship_White);
	dessiner_pixel(21, 26, Spaceship_Violet);
	dessiner_pixel(22, 26, Spaceship_Red_Pastel);
	dessiner_pixel(23, 26, Spaceship_Violet);
	dessiner_pixel(24, 26, Spaceship_Red_Pastel);
	dessiner_pixel(25, 26, Spaceship_Orange);
	dessiner_pixel(26, 26, Spaceship_Red_Pastel);
	dessiner_pixel(27, 26, Spaceship_White);
	dessiner_pixel(28, 26, Spaceship_Red_Pastel);
	dessiner_pixel(29, 26, Spaceship_Red_Pastel);
	dessiner_pixel(30, 26, Spaceship_White);

	dessiner_pixel(17, 27, Spaceship_White);
	dessiner_pixel(18, 27, Spaceship_Violet);
	dessiner_pixel(19, 27, Spaceship_Violet);
	dessiner_pixel(20, 27, Spaceship_White);
	dessiner_pixel(21, 27, Spaceship_Violet);
	dessiner_pixel(22, 27, Spaceship_Red_Pastel);
	dessiner_pixel(23, 27, Spaceship_Violet);
	dessiner_pixel(24, 27, Spaceship_Red_Pastel);
	dessiner_pixel(25, 27, Spaceship_Orange);
	dessiner_pixel(26, 27, Spaceship_Red_Pastel);
	dessiner_pixel(27, 27, Spaceship_White);
	dessiner_pixel(28, 27, Spaceship_Red_Pastel);
	dessiner_pixel(29, 27, Spaceship_Red_Pastel);
	dessiner_pixel(30, 27, Spaceship_White);

	dessiner_pixel(17, 28, Spaceship_White);
	dessiner_pixel(18, 28, Spaceship_Red_Pastel);
	dessiner_pixel(19, 28, Spaceship_Red_Pastel);
	dessiner_pixel(20, 28, Spaceship_White);
	dessiner_pixel(21, 28, Spaceship_Violet);
	dessiner_pixel(22, 28, Spaceship_Red_Pastel);
	dessiner_pixel(23, 28, Spaceship_Violet);
	dessiner_pixel(24, 28, Spaceship_Red_Pastel);
	dessiner_pixel(25, 28, Spaceship_Orange);
	dessiner_pixel(26, 28, Spaceship_Red_Pastel);
	dessiner_pixel(27, 28, Spaceship_White);
	dessiner_pixel(28, 28, Spaceship_Orange);
	dessiner_pixel(29, 28, Spaceship_Orange);
	dessiner_pixel(30, 28, Spaceship_White);

	dessiner_pixel(17, 29, Spaceship_White);
	dessiner_pixel(18, 29, Spaceship_Violet);
	dessiner_pixel(19, 29, Spaceship_Red_Pastel);
	dessiner_pixel(20, 29, Spaceship_White);
	dessiner_pixel(21, 29, Spaceship_White);
	dessiner_pixel(22, 29, Spaceship_Violet);
	dessiner_pixel(23, 29, Spaceship_Violet);
	dessiner_pixel(24, 29, Spaceship_Red_Pastel);
	dessiner_pixel(25, 29, Spaceship_Red_Pastel);
	dessiner_pixel(26, 29, Spaceship_White);
	dessiner_pixel(27, 29, Spaceship_White);
	dessiner_pixel(28, 29, Spaceship_Orange);
	dessiner_pixel(29, 29, Spaceship_Red_Pastel);
	dessiner_pixel(30, 29, Spaceship_White);

	dessiner_pixel(17, 30, Spaceship_White);
	dessiner_pixel(18, 30, Spaceship_Red_Pastel);
	dessiner_pixel(19, 30, Spaceship_Violet);
	dessiner_pixel(20, 30, Spaceship_Violet);
	dessiner_pixel(21, 30, Spaceship_Violet);
	dessiner_pixel(22, 30, Spaceship_White);
	dessiner_pixel(23, 30, Spaceship_White);
	dessiner_pixel(24, 30, Spaceship_White);
	dessiner_pixel(25, 30, Spaceship_White);
	dessiner_pixel(26, 30, Spaceship_Red_Pastel);
	dessiner_pixel(27, 30, Spaceship_Red_Pastel);
	dessiner_pixel(28, 30, Spaceship_Red_Pastel);
	dessiner_pixel(29, 30, Spaceship_Orange);
	dessiner_pixel(30, 30, Spaceship_White);

	dessiner_pixel(17, 31, Spaceship_White);
	dessiner_pixel(18, 31, Spaceship_Red_Pastel);
	dessiner_pixel(19, 31, Spaceship_Red_Pastel);
	dessiner_pixel(20, 31, Spaceship_White);
	dessiner_pixel(21, 31, Spaceship_Violet);
	dessiner_pixel(22, 31, Spaceship_Violet);
	dessiner_pixel(23, 31, Spaceship_Violet);
	dessiner_pixel(24, 31, Spaceship_Red_Pastel);
	dessiner_pixel(25, 31, Spaceship_Red_Pastel);
	dessiner_pixel(26, 31, Spaceship_Red_Pastel);
	dessiner_pixel(27, 31, Spaceship_White);
	dessiner_pixel(28, 31, Spaceship_Orange);
	dessiner_pixel(29, 31, Spaceship_Orange);
	dessiner_pixel(30, 31, Spaceship_White);

	dessiner_pixel(17, 32, Spaceship_White);
	dessiner_pixel(18, 32, Spaceship_Violet);
	dessiner_pixel(19, 32, Spaceship_Red_Pastel);
	dessiner_pixel(20, 32, Spaceship_White);
	dessiner_pixel(21, 32, Spaceship_Violet);
	dessiner_pixel(22, 32, Spaceship_Violet);
	dessiner_pixel(23, 32, Spaceship_Violet);
	dessiner_pixel(24, 32, Spaceship_Red_Pastel);
	dessiner_pixel(25, 32, Spaceship_Red_Pastel);
	dessiner_pixel(26, 32, Spaceship_Red_Pastel);
	dessiner_pixel(27, 32, Spaceship_White);
	dessiner_pixel(28, 32, Spaceship_Orange);
	dessiner_pixel(29, 32, Spaceship_Red_Pastel);
	dessiner_pixel(30, 32, Spaceship_White);

	dessiner_pixel(17, 33, Spaceship_White);
	dessiner_pixel(18, 33, Spaceship_Red_Pastel);
	dessiner_pixel(19, 33, Spaceship_Violet);
	dessiner_pixel(20, 33, Spaceship_Violet);
	dessiner_pixel(21, 33, Spaceship_Violet);
	dessiner_pixel(22, 33, Spaceship_Violet);
	dessiner_pixel(23, 33, Spaceship_Violet);
	dessiner_pixel(24, 33, Spaceship_Red_Pastel);
	dessiner_pixel(25, 33, Spaceship_Red_Pastel);
	dessiner_pixel(26, 33, Spaceship_Red_Pastel);
	dessiner_pixel(27, 33, Spaceship_Red_Pastel);
	dessiner_pixel(28, 33, Spaceship_Red_Pastel);
	dessiner_pixel(29, 33, Spaceship_Orange);
	dessiner_pixel(30, 33, Spaceship_White);

	dessiner_pixel(17, 34, Spaceship_White);
	dessiner_pixel(18, 34, Spaceship_Red_Pastel);
	dessiner_pixel(19, 34, Spaceship_Red_Pastel);
	dessiner_pixel(20, 34, Spaceship_White);
	dessiner_pixel(21, 34, Spaceship_White);
	dessiner_pixel(22, 34, Spaceship_Violet);
	dessiner_pixel(23, 34, Spaceship_Violet);
	dessiner_pixel(24, 34, Spaceship_Red_Pastel);
	dessiner_pixel(25, 34, Spaceship_Red_Pastel);
	dessiner_pixel(26, 34, Spaceship_White);
	dessiner_pixel(27, 34, Spaceship_White);
	dessiner_pixel(28, 34, Spaceship_Orange);
	dessiner_pixel(29, 34, Spaceship_Orange);
	dessiner_pixel(30, 34, Spaceship_White);

	dessiner_pixel(17, 35, Spaceship_White);
	dessiner_pixel(18, 35, Spaceship_Red_Pastel);
	dessiner_pixel(19, 35, Spaceship_Red_Pastel);
	dessiner_pixel(20, 35, Spaceship_White);
	//--
	dessiner_pixel(22, 35, Spaceship_White);
	dessiner_pixel(23, 35, Spaceship_White);
	dessiner_pixel(24, 35, Spaceship_White);
	dessiner_pixel(25, 35, Spaceship_White);
	//--
	dessiner_pixel(27, 35, Spaceship_White);
	dessiner_pixel(28, 35, Spaceship_Orange);
	dessiner_pixel(29, 35, Spaceship_Orange);
	dessiner_pixel(30, 35, Spaceship_White);

	dessiner_pixel(17, 36, Spaceship_White);
	dessiner_pixel(18, 36, Spaceship_Red_Pastel);
	dessiner_pixel(19, 36, Spaceship_Violet);
	dessiner_pixel(20, 36, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(27, 36, Spaceship_White);
	dessiner_pixel(28, 36, Spaceship_Red_Pastel);
	dessiner_pixel(29, 36, Spaceship_Orange);
	dessiner_pixel(30, 36, Spaceship_White);

	dessiner_pixel(17, 37, Spaceship_White);
	dessiner_pixel(18, 37, Spaceship_Red_Pastel);
	dessiner_pixel(19, 37, Spaceship_Violet);
	dessiner_pixel(20, 37, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(27, 37, Spaceship_White);
	dessiner_pixel(28, 37, Spaceship_Red_Pastel);
	dessiner_pixel(29, 37, Spaceship_Orange);
	dessiner_pixel(30, 37, Spaceship_White);

	dessiner_pixel(17, 38, Spaceship_White);
	dessiner_pixel(18, 38, Spaceship_Red_Pastel);
	dessiner_pixel(19, 38, Spaceship_Red_Pastel);
	dessiner_pixel(20, 38, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(27, 38, Spaceship_White);
	dessiner_pixel(28, 38, Spaceship_Orange);
	dessiner_pixel(29, 38, Spaceship_Orange);
	dessiner_pixel(30, 38, Spaceship_White);

	dessiner_pixel(17, 39, Spaceship_White);
	dessiner_pixel(18, 39, Spaceship_Red_Pastel);
	dessiner_pixel(19, 39, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(28, 39, Spaceship_White);
	dessiner_pixel(29, 39, Spaceship_Orange);
	dessiner_pixel(30, 39, Spaceship_White);

	dessiner_pixel(17, 40, Spaceship_White);
	dessiner_pixel(18, 40, Spaceship_White);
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
	dessiner_pixel(29, 40, Spaceship_White);
	dessiner_pixel(30, 40, Spaceship_White);

	dessiner_pixel(17, 40, Spaceship_White);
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
	dessiner_pixel(30, 40, Spaceship_White);

	//---Aile gauche ---

	dessiner_pixel(8 , 26, Spaceship_White);

	dessiner_pixel(8 , 27, Spaceship_White);
	dessiner_pixel(9 , 27, Spaceship_White);

	dessiner_pixel(8 , 28, Spaceship_White);
	dessiner_pixel(9 , 28, Spaceship_Violet);
	dessiner_pixel(10, 28, Spaceship_White);
	dessiner_pixel(11, 28, Spaceship_White);
	dessiner_pixel(12, 28, Spaceship_White);
	dessiner_pixel(13, 28, Spaceship_White);
	dessiner_pixel(14, 28, Spaceship_White);
	dessiner_pixel(15, 28, Spaceship_White);
	dessiner_pixel(16, 28, Spaceship_White);

	dessiner_pixel(8 , 29, Spaceship_White);
	dessiner_pixel(9 , 29, Spaceship_Violet);
	dessiner_pixel(10, 29, Spaceship_Red_Pastel);
	dessiner_pixel(11, 29, Spaceship_Red_Pastel);
	dessiner_pixel(12, 29, Spaceship_Red_Pastel);
	dessiner_pixel(13, 29, Spaceship_Red_Pastel);
	dessiner_pixel(14, 29, Spaceship_Red_Pastel);
	dessiner_pixel(15, 29, Spaceship_Red_Pastel);
	dessiner_pixel(16, 29, Spaceship_Violet);

	dessiner_pixel(8, 30, Spaceship_White);
	dessiner_pixel(9, 30, Spaceship_Violet);
	dessiner_pixel(10, 30, Spaceship_Red_Pastel);
	dessiner_pixel(11, 30, Spaceship_Violet);
	dessiner_pixel(12, 30, Spaceship_Violet);
	dessiner_pixel(13, 30, Spaceship_Violet);
	dessiner_pixel(14, 30, Spaceship_Red_Pastel);
	dessiner_pixel(15, 30, Spaceship_Red_Pastel);
	dessiner_pixel(16, 30, Spaceship_Violet);

	dessiner_pixel(8, 31, Spaceship_White);
	dessiner_pixel(9, 31, Spaceship_Violet);
	dessiner_pixel(10, 31, Spaceship_Red_Pastel);
	dessiner_pixel(11, 31, Spaceship_Violet);
	dessiner_pixel(12, 31, Spaceship_Violet);
	dessiner_pixel(13, 31, Spaceship_Red_Pastel);
	dessiner_pixel(14, 31, Spaceship_Red_Pastel);
	dessiner_pixel(15, 31, Spaceship_Red_Pastel);
	dessiner_pixel(16, 31, Spaceship_Violet);

	dessiner_pixel(8, 32, Spaceship_White);
	dessiner_pixel(9, 32, Spaceship_Violet);
	dessiner_pixel(10, 32, Spaceship_Red_Pastel);
	dessiner_pixel(11, 32, Spaceship_Violet);
	dessiner_pixel(12, 32, Spaceship_Red_Pastel);
	dessiner_pixel(13, 32, Spaceship_Red_Pastel);
	dessiner_pixel(14, 32, Spaceship_Red_Pastel);
	dessiner_pixel(15, 32, Spaceship_Red_Pastel);
	dessiner_pixel(16, 32, Spaceship_Violet);

	dessiner_pixel(8, 33, Spaceship_White);
	dessiner_pixel(9, 33, Spaceship_Violet);
	dessiner_pixel(10, 33, Spaceship_Red_Pastel);
	dessiner_pixel(11, 33, Spaceship_Red_Pastel);
	dessiner_pixel(12, 33, Spaceship_Red_Pastel);
	dessiner_pixel(13, 33, Spaceship_Red_Pastel);
	dessiner_pixel(14, 33, Spaceship_Red_Pastel);
	dessiner_pixel(15, 33, Spaceship_Violet);
	dessiner_pixel(16, 33, Spaceship_Violet);

	dessiner_pixel(8, 34, Spaceship_White);
	dessiner_pixel(9, 34, Spaceship_White);
	dessiner_pixel(10, 34, Spaceship_White);
	dessiner_pixel(11, 34, Spaceship_Red_Pastel);
	dessiner_pixel(12, 34, Spaceship_Red_Pastel);
	dessiner_pixel(13, 34, Spaceship_Red_Pastel);
	dessiner_pixel(14, 34, Spaceship_Red_Pastel);
	dessiner_pixel(15, 34, Spaceship_Violet);
	dessiner_pixel(16, 34, Spaceship_Violet);

	dessiner_pixel(8, 35, Spaceship_White);
	//--
	//--
	dessiner_pixel(11, 35, Spaceship_White);
	dessiner_pixel(12, 35, Spaceship_White);
	dessiner_pixel(13, 35, Spaceship_White);
	dessiner_pixel(14, 35, Spaceship_Red_Pastel);
	dessiner_pixel(15, 35, Spaceship_Violet);
	dessiner_pixel(16, 35, Spaceship_Violet);

	//--
	//--
	//--
	//--
	//--
	//--
	dessiner_pixel(14, 36, Spaceship_White);
	dessiner_pixel(15, 36, Spaceship_White);
	dessiner_pixel(16, 36, Spaceship_White);

	//--- Aile droite ---

	dessiner_pixel(39, 26, Spaceship_White);

	dessiner_pixel(38, 27, Spaceship_White);
	dessiner_pixel(39, 27, Spaceship_White);

	dessiner_pixel(31, 28, Spaceship_White);
	dessiner_pixel(32, 28, Spaceship_White);
	dessiner_pixel(33, 28, Spaceship_White);
	dessiner_pixel(34, 28, Spaceship_White);
	dessiner_pixel(35, 28, Spaceship_White);
	dessiner_pixel(36, 28, Spaceship_White);
	dessiner_pixel(37, 28, Spaceship_White);
	dessiner_pixel(38, 28, Spaceship_Red_Pastel);
	dessiner_pixel(39, 28, Spaceship_White);

	dessiner_pixel(31, 29, Spaceship_Red_Pastel);
	dessiner_pixel(32, 29, Spaceship_Orange);
	dessiner_pixel(33, 29, Spaceship_Orange);
	dessiner_pixel(34, 29, Spaceship_Orange);
	dessiner_pixel(35, 29, Spaceship_Orange);
	dessiner_pixel(36, 29, Spaceship_Orange);
	dessiner_pixel(37, 29, Spaceship_Orange);
	dessiner_pixel(38, 29, Spaceship_Red_Pastel);
	dessiner_pixel(39, 29, Spaceship_White);

	dessiner_pixel(31, 30, Spaceship_Red_Pastel);
	dessiner_pixel(32, 30, Spaceship_Orange);
	dessiner_pixel(33, 30, Spaceship_Orange);
	dessiner_pixel(34, 30, Spaceship_Red_Pastel);
	dessiner_pixel(35, 30, Spaceship_Red_Pastel);
	dessiner_pixel(36, 30, Spaceship_Red_Pastel);
	dessiner_pixel(37, 30, Spaceship_Orange);
	dessiner_pixel(38, 30, Spaceship_Red_Pastel);
	dessiner_pixel(39, 30, Spaceship_White);

	dessiner_pixel(31, 31, Spaceship_Red_Pastel);
	dessiner_pixel(32, 31, Spaceship_Orange);
	dessiner_pixel(33, 31, Spaceship_Orange);
	dessiner_pixel(34, 31, Spaceship_Orange);
	dessiner_pixel(35, 31, Spaceship_Red_Pastel);
	dessiner_pixel(36, 31, Spaceship_Red_Pastel);
	dessiner_pixel(37, 31, Spaceship_Orange);
	dessiner_pixel(38, 31, Spaceship_Red_Pastel);
	dessiner_pixel(39, 31, Spaceship_White);

	dessiner_pixel(31, 32, Spaceship_Red_Pastel);
	dessiner_pixel(32, 32, Spaceship_Red_Pastel);
	dessiner_pixel(33, 32, Spaceship_Orange);
	dessiner_pixel(34, 32, Spaceship_Orange);
	dessiner_pixel(35, 32, Spaceship_Orange);
	dessiner_pixel(36, 32, Spaceship_Red_Pastel);
	dessiner_pixel(37, 32, Spaceship_Orange);
	dessiner_pixel(38, 32, Spaceship_Red_Pastel);
	dessiner_pixel(39, 32, Spaceship_White);

	dessiner_pixel(31, 33, Spaceship_Red_Pastel);
	dessiner_pixel(32, 33, Spaceship_Red_Pastel);
	dessiner_pixel(33, 33, Spaceship_Orange);
	dessiner_pixel(34, 33, Spaceship_Orange);
	dessiner_pixel(35, 33, Spaceship_Orange);
	dessiner_pixel(36, 33, Spaceship_Orange);
	dessiner_pixel(37, 33, Spaceship_Orange);
	dessiner_pixel(38, 33, Spaceship_Red_Pastel);
	dessiner_pixel(39, 33, Spaceship_White);

	dessiner_pixel(31, 34, Spaceship_Red_Pastel);
	dessiner_pixel(32, 34, Spaceship_Red_Pastel);
	dessiner_pixel(33, 34, Spaceship_Orange);
	dessiner_pixel(34, 34, Spaceship_Orange);
	dessiner_pixel(35, 34, Spaceship_Orange);
	dessiner_pixel(36, 34, Spaceship_Orange);
	dessiner_pixel(37, 34, Spaceship_White);
	dessiner_pixel(38, 34, Spaceship_White);
	dessiner_pixel(39, 34, Spaceship_White);

	dessiner_pixel(31, 35, Spaceship_Red_Pastel);
	dessiner_pixel(32, 35, Spaceship_Red_Pastel);
	dessiner_pixel(33, 35, Spaceship_Orange);
	dessiner_pixel(34, 35, Spaceship_White);
	dessiner_pixel(35, 35, Spaceship_White);
	dessiner_pixel(36, 35, Spaceship_White);
	//--
	//--
	dessiner_pixel(39, 35, Spaceship_White);

	dessiner_pixel(31, 36, Spaceship_White);
	dessiner_pixel(32, 36, Spaceship_White);
	dessiner_pixel(33, 36, Spaceship_White);
	//--
	//--
	//--
	//--
	//--
	//--
}


void effacer_joueur(unsigned char position){
	dessiner_pixel(26 + (56 + 3) * position, 300, Black);
	dessiner_pixel(27 + (56 + 3) * position, 299, Black);
	dessiner_pixel(28 + (56 + 3) * position, 298, Black);
	dessiner_pixel(29 + (56 + 3) * position, 299, Black);
	dessiner_pixel(30 + (56 + 3) * position, 300, Black);
}



void dessiner_ligne(unsigned int x, unsigned int y, unsigned int l,unsigned int e, char orientation, unsigned short color)
{
	int i,j;
	if(orientation=='v')
	{
		for(j=y;j<=y+l;j++)
		{
			lcd_SetCursor(x,j);//on place le curseur � la bonne position
			rw_data_prepare();
			for(i=0;i<=e;i++)
			{
				write_data(color);//on trace un point et on passe � la position suivante
			}
		}
	}
	else//orientation='h'
	{
		for(j=y;j<=y+e;j++)
		{
			lcd_SetCursor(x,j);//on place le curseur � la bonne position
			rw_data_prepare();
			for(i=0;i<=l;i++)
			{
				write_data(color);//on trace un point et on passe � la position suivante
			}
		}
	}
}

void dessiner_pixel(unsigned int x, unsigned int y, unsigned short color){
	lcd_SetCursor(x,y);//on place le curseur � la bonne position
	rw_data_prepare();
	write_data(color);
}

void dessiner_rect(unsigned int x, unsigned int y, unsigned int lng, unsigned int lrg, unsigned int e, unsigned short plein, unsigned short e_color, unsigned short bg_color)
{
	//dessiner fond
	if(plein==1)
	{
		dessiner_ligne(x,y,lng,lrg,'h',bg_color);
	}
	
	//dessiner bordures
	dessiner_ligne(x,y,lng,e,'h',e_color);
	dessiner_ligne(x+lng-e,y,lrg,e,'v',e_color);
	dessiner_ligne(x,y+lrg-e,lng,e,'h',e_color);
	dessiner_ligne(x,y,lrg,e,'v',e_color);
}

