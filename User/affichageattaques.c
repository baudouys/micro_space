#include "affichageattaques.h"

int i ;	// Variable pour choisir une attaque random

// Fonction d'affichage d'une attaque valant 2
void Afficher_Attaque2(){
	int i = rand()%4 ;	// Génération d'un entier entre 0 et 3
	
	switch (i){		
		case 0 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);	// Dessin de l'attaque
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


// Fonction d'affichage d'une attaque valant 3
void Afficher_Attaque3(){
	int i = rand()%6 ;
	
	switch (i){		
		case 0 :	
				dessiner_rect(15,25,50,50,2,1,White,Black);	// Dessin de l'attaque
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

// Fonction d'affichage d'une attaque valant 6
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

// Fonction d'affichage d'une attaque spéciale, valant 2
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