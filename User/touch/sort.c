#include "sort.h"
#include "constantes.h"
#include "global.h" // fichier contenant toutes les déclarations de variables globales

void version_sort(){
	switch (sort){
  case 2 :
		sort = sort*10 + TC0 % 4 + 1;
	  break;
	case 4 :
		sort = sort*10 + TC0 % 6 + 1;
    break;
  case 7 :
	  sort = sort*10 + TC0 % 4 + 1;
	  break;
  case 16 :
		if(vitesse_augmenter){sort = 16*10 + 2;}
		else{
		  if(TC0 % 2 == 0){sort = 16*10 + 2;}
			else{
			  sort = 16*10 + 1;
				vitesse_augmenter = TRUE;
				vitesse_musique = 0.8;
			}
		}
  break;
  }
}
