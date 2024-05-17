#include "sorts.h"
#include "global.h" // fichier contenant toutes les déclarations de variables globales

#define TC2 *(uint32_t *)0x40090008 // Pointeur vers le registre qui contient la valeur du timer counter du timmer 2

void version_sort(){
	switch (sort){
  case 2 :
		sort = sort*10 + TC2 % 4 + 1;
	  break;
	case 4 :
		sort = sort*10 + TC2 % 6 + 1;
    break;
  case 7 :
	  sort = sort*10 + TC2 % 4 + 1;
	  break;
  case 16 :
		if(vitesse_augmenter){sort = 16*10 + 2;}
		else{
		  if(TC2 % 2 == 0){sort = 16*10 + 2;}
			else{
			  sort = 16*10 + 1;
				vitesse_augmenter = TRUE;
				vitesse_defilement = 1;
			}
		}
  break;
  }
}
