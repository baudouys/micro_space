#include "affichageattaques.h"

int i ;

void Afficher_Attaque2(){
	int i = rand()%4 ;
	
	switch (i){		
		case 0 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
		break;
		
		case 1 :	
				dessiner_rect(65,25,50,50,2,1,White,Black);
		break;
		
		case 2 :	
				dessiner_rect(115,25,50,50,2,1,White,Black);
		break;
		
		case 3 :	
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;
	}
}


void Afficher_Attaque3(){
	int i = rand()%6 ;
	
	switch (i){		
		case 0 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
				dessiner_rect(65,25,50,50,2,1,White,Black);
		break;
		
		case 1 :	
				dessiner_rect(65,25,50,50,2,1,White,Black);
				dessiner_rect(115,25,50,50,2,1,White,Black);
		break;
		
		case 2 :	
				dessiner_rect(115,25,50,50,2,1,White,Black);
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;
		
		case 3 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
				dessiner_rect(115,25,50,50,2,1,White,Black);
		break;
		
		case 4 :	
				dessiner_rect(65,25,50,50,2,1,White,Black);
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;
		
		case 5 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;	
	}
}

void Afficher_Attaque6(){
	int i = rand()%4 ;
	
	switch (i){		
		case 0 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
				dessiner_rect(65,25,50,50,2,1,White,Black);
				dessiner_rect(115,25,50,50,2,1,White,Black);
		break;
		
		case 1 :	
				dessiner_rect(65,25,50,50,2,1,White,Black);
				dessiner_rect(115,25,50,50,2,1,White,Black);
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;
		
		case 2 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
				dessiner_rect(65,25,50,50,2,1,White,Black);
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;
		
		case 3 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);
				dessiner_rect(115,25,50,50,2,1,White,Black);
				dessiner_rect(165,25,50,50,2,1,White,Black);
		break;	
	}
}


void Afficher_AttaqueS(){
	int i = rand()%4 ;
	
	switch (i){		
		case 0 :	
		break;
		
		case 1 :	
		break;
		
		case 2 :	
		break;
		
		case 3 :	
		break;	
	}
}