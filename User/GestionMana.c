#include "GestionMana.h"


int mana;

void InitialisationMana(){
	char chaine[20];
	int n;
	int i;
	mana = 8;
	for (i=0; i<mana; i++){
		dessiner_rect(15+10*i,300,10,10,2,1,White,Red);
	}
	n=sprintf(chaine,"Mana ok");
	LCD_write_english_string (32,160,chaine,White,Blue);
}

void AugmentationMana(){
	//à faire avec un timer (se caler sur le timer du défilement)
	//(if (cptMana >= 10) AugmentationMana(); avec #include GestionMana.h
	if (mana <20) mana = mana + 1;
}

void DiminutionMana(){
	if (messagebluetooth == 1){
			switch (MessageRecu){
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

void AffichageMana(){
	int i;
	for (i=0; i<mana; i++){
		dessiner_rect(15+10*i,300,10,10,2,1,White,Red);
	}
}