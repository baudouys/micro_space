#include "GestionMana.h"

//Gestion du mana (barre "d'énergie" du joueur téléphone)

// Initialisation de la barre de mana
void InitialisationMana(){
	char chaine[20];
	int n;
	int i;
	mana = 10;	// Valeur initiale du mana
	
	// Initialisation de la barre de mana sur telephone valant 10
	n = sprintf(MessageEnvoye,"*G%d*",mana);
	UART_Send(LPC_UART0, MessageEnvoye, 64, NONE_BLOCKING) ;
	
	// Ecriture pour valider l'initialisation du mana
	n=sprintf(chaine,"Mana ok");
	LCD_write_english_string (32,160,chaine,White,Blue);	
}


// Augmentation du mana selon un timer
void AugmentationMana(){
	//à faire avec un timer (se caler sur le timer du défilement)
	//(if (cptTimeMana >= 10) AugmentationMana(); avec #include GestionMana.h
	if (mana <25) mana = mana + 1;	// Si le mana n'est pas maximal, on ajout 1 toutes les secondes
	AffichageMana();
}


// Diminution du mana selon l'attaque sélectionnée
void DiminutionMana(){
	if (messagebluetooth == 1){	// Si un message bluetooth est reçu
			switch (MessageRecu){	// Diminuer la valeur du mana selon la valeur de MessageRecu
				case '2':
					if (mana >= 2) mana = mana - 2;
				break;
				case '4':
						if (mana >= 4) mana = mana - 4;
				break;
				case '7':
						if (mana >= 7) mana = mana - 7;
				break;
				case 's':
						if (mana >= 16) mana = mana - 16;
				break;
			}
	}
	AffichageMana();
}


// Affichage de la barre du mana avec la nouvelle valeur
void AffichageMana(){
	int n;	
	n = sprintf(MessageEnvoye,"*G%d*",mana);
	UART_Send(LPC_UART0, MessageEnvoye, 64, NONE_BLOCKING) ;
	
}