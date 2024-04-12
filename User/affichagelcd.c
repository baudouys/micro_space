#include "touch/ili_lcd_general.h"
#include "touch/lcd_api.h"
#include "touch/touch_panel.h"
#include "affichagelcd.h"
#include "globaldec.h"


SORT Historique[Longueur_Historique]; // Historique des sorts lancées actuellement à l'écran;
SORT SORT_NULL = {0,0,0};	

//--------------------------------------
//      Procédure init_Historique
//--------------------------------------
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


void dessiner_test(){
	SORT extra = Historique[0];

}

char est_dans_ecran(int x, int y){
	return((x >= 0 && x < 240) && (y >= 0 && y < 320));
}

void dessiner_extra(unsigned char hauteur){
	int x;
	int y;
	for(x = 20; x < 40; x++){
		for(y = hauteur; y < hauteur + 20; y++){
			if (est_dans_ecran(x,y))
			{
				dessiner_pixel(x, y, Red);
			}
		}
	}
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

