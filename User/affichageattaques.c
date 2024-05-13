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


// Fonction d'affichage d'une attaque valant 4
void Afficher_Attaque4(){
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

// Fonction d'affichage d'une attaque valant 7
void Afficher_Attaque7(){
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
	char chaine [50] ;
	int n ;
	int i = rand()%3 ;
	int j ;
	switch (i){		
		
		case 0 :	//colonne à une extrémité bloquée temporairement
			j = rand()%2 ; // random pour choisir la colonne
			switch (j){
				case 0 : // blocage de la première colonne
						dessiner_rect(15,15,50,250,2,1,White,Black);					
				break;
				
				case 1 :	//blocage de la dernière colonne		
						dessiner_rect(165,15,50,250,2,1,White,Black);
				break;
			}
			
		break;
		
		case 1 :	//Configuration de bloc prédéfinie
			j = rand()%2 ; // random pour choisir la configuration (droite ou gauche)
			switch (j){
				case 0 : // premier trou à gauche (config gauche)	
					
					dessiner_rect(65,25,50,50,2,1,White,Black);
					dessiner_rect(115,25,50,50,2,1,White,Black);
					dessiner_rect(165,25,50,50,2,1,White,Black);
				
					dessiner_rect(15,125,50,50,2,1,White,Black);
					dessiner_rect(65,125,50,50,2,1,White,Black);
					dessiner_rect(115,125,50,50,2,1,White,Black);
				
					dessiner_rect(65,225,50,50,2,1,White,Black);
					dessiner_rect(115,225,50,50,2,1,White,Black);
					dessiner_rect(165,225,50,50,2,1,White,Black);
				
				break;
				
				case 1 :	// premier trou à droite (config droite)				

					dessiner_rect(15,25,50,50,2,1,White,Black);
					dessiner_rect(65,25,50,50,2,1,White,Black);
					dessiner_rect(115,25,50,50,2,1,White,Black);
				
					dessiner_rect(65,125,50,50,2,1,White,Black);
					dessiner_rect(115,125,50,50,2,1,White,Black);
					dessiner_rect(165,125,50,50,2,1,White,Black);
				
					dessiner_rect(15,225,50,50,2,1,White,Black);
					dessiner_rect(65,225,50,50,2,1,White,Black);
					dessiner_rect(115,225,50,50,2,1,White,Black);		
				
				break;
			}
		break;
		
		case 2 :	// vitesse de défilement accélérée d'un facteur 2
			n=sprintf(chaine,"acceleratioooon");
			LCD_write_english_string (32,100,chaine,White,Blue);
		break;
			
	}
}