#include "GestionMana.h"

//Gestion du mana (barre "d'énergie" du joueur téléphone)

// Initialisation de la barre de mana
void InitialisationMana(){
	char chaine[20];
	int n;
	int i;
	mana = 8;	// Valeur initiale du mana
	
	for (i=0; i<mana; i++){	// Dessin de la barre de mana (1 rectangle rouge correspondant à 1 point de mana)
		dessiner_rect(15+10*i,300,10,10,2,1,White,Red);
	}
	
	// Ecriture pour valider l'initialisation du mana
	n=sprintf(chaine,"Mana ok");
	LCD_write_english_string (32,160,chaine,White,Blue);
}


// Augmentation du mana selon un timer
void AugmentationMana(){
	//à faire avec un timer (se caler sur le timer du défilement)
	//(if (cptMana >= 10) AugmentationMana(); avec #include GestionMana.h
	if (mana <20) mana = mana + 1;	// Si le mana n'est pas maximal, on ajout 1 toutes les secondes
}


// Diminution du mana selon l'attaque sélectionnée
void DiminutionMana(){
	if (messagebluetooth == 1){	// Si un message bluetooth est reçu
			switch (MessageRecu){	// Diminuer la valeur du mana selon la valeur de MessageRecu
				case '2':
					if (mana >= 2) mana = mana - 2;
				break;
				case '3':
						if (mana >= 3) mana = mana - 3;
				break;
				case '6':
						if (mana >= 6) mana = mana - 6;
				break;
				case 's':
						if (mana >= 16) mana = mana - 16;
				break;
			}
	}
}


// Affichage de la barre du mana avec la nouvelle valeur
void AffichageMana(){
	int i;
	for (i=0; i<mana; i++){
		dessiner_rect(15+10*i,300,10,10,2,1,White,Red);
	}
}