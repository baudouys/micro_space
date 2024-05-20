#include "historique.h"
#include "global.h" // fichier contenant toutes les d?clarations de variables globales

void init_histo(){
  char i;
	el_histo temp;
	temp.id_sort = 0;
  temp.hauteur = 0;
	for(i = 0; i < NOMBRE_SORT; i++){historique[i] = temp;}
}

void ajouter_histo(el_histo ptit_nouveau){
  char i;
	i = 0;
	while(historique[i].id_sort != 0 && i < NOMBRE_SORT){i++;}
	if(i < NOMBRE_SORT){historique[i] = ptit_nouveau;}
}

void maj(){
  char i;
	for(i = 0; i < NOMBRE_SORT; i++){
	  if(historique[i].hauteur > 319){
		  el_histo temp;
	    temp.id_sort = 0;
      temp.hauteur = 0;
			historique[i] = temp;
		}
		else{historique[i].hauteur += 4;}
	}
}

//void collision(){
//  char i;
//	for(i = 0; i < 10; i++){
//		char id;
//		id = historique[i].id_sort;
//		if((position_joueur == 0 && (id == 24 || id == 44 || id == 45 || id == 46 || id == 72 || id == 73 || id == 74))
//	     || (position_joueur == 1 && (id == 23 || id == 42 || id == 43 || id == 46 || id == 71 || id == 73 || id == 74))
//	     || (position_joueur == 2 && (id == 22 || id == 41 || id == 43 || id == 45 || id == 71 || id == 72 || id == 74))
//	     || (position_joueur == 3 && (id == 21 || id == 41 || id == 42 || id == 44 || id == 71 || id == 72 || id == 73))){
//      int haut = historique[i].hauteur;
//      if(haut > 216 && haut < 312){crash = TRUE;}
//    }
//	}
//}

void collision(){
  char i;
	for(i = 0; i < NOMBRE_SORT; i++){
		char id;
		int pos;
		id = historique[i].id_sort;
		pos = historique[i].hauteur;
		if(pos > 216 && pos < 312){
		  if(((position_joueur < 63) && (id == 24 || id == 44 || id == 45 || id == 46 || id == 72 || id == 73 || id == 74)) ||
         ((position_joueur > 41) && (position_joueur < 119) && (id == 23 || id == 42 || id == 43 || id == 46 || id == 71 || id == 73 || id == 74)) ||
         ((position_joueur > 97) && (position_joueur < 175) && (id == 22 || id == 41 || id == 43 || id == 45 || id == 71 || id == 72 || id == 74)) ||
         ((position_joueur > 209) && (id == 21 || id == 41 || id == 42 || id == 44 || id == 71 || id == 72 || id == 73))){crash = TRUE;}
		}
  }
}