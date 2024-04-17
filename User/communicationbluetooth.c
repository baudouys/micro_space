#include "communicationbluetooth.h"
#include "affichageattaques.h"

volatile int data_received = 0;
char rx_buffer[BUFFER_SIZE];
int rx_index = 0; 
int n;

void InitialisationBluetooth(){
	char chaine[50];

	
	UART_CFG_Type maConfig; // variable qui accueille notre configuration
	PINSEL_CFG_Type mesPIN;
	
	// Configuration de l'UART 
	maConfig.Baud_rate = 38400; // 38400 bauds
	maConfig.Databits = UART_DATABIT_8; // 1 octet
	maConfig.Parity = UART_PARITY_NONE; // 
	maConfig.Stopbits = UART_STOPBIT_1;  // 
	
	UART_Init(LPC_UART0, &maConfig);  // Configuration de l'UART 
	
	/*
	// Configuration de P0.2	
	mesPIN.Portnum = PINSEL_PORT_0;
	mesPIN.Pinnum = PINSEL_PIN_2;
	mesPIN.Funcnum = PINSEL_FUNC_1;
	mesPIN.Pinmode = PINSEL_PINMODE_TRISTATE;
	mesPIN.OpenDrain = PINSEL_PINMODE_NORMAL;
	
	PINSEL_ConfigPin(&mesPIN);
	
	// configurer P0.3
	mesPIN.Pinnum = PINSEL_PIN_3;	
	PINSEL_ConfigPin(&mesPIN);
	*/
	
	UART_TxCmd(LPC_UART0,ENABLE); //Transmission de messages autorisée
	
	NVIC_EnableIRQ(UART0_IRQn);	// Autorisation des interruptions
	UART_IntConfig(LPC_UART0, UART_INTCFG_RBR,ENABLE);
	
	// Fin de l'initialisation avec un message ok sur l'écran
	n=sprintf(chaine,"bluetooth ok");
	LCD_write_english_string (32,100,chaine,White,Blue);
}


// Fonction d'interruption pour l'UART0
void UART0_IRQHandler(void) { 
	messagebluetooth = 1;	// Indicateur qu'un message est reçu
	MessageRecu = UART_ReceiveByte(LPC_UART0);	// Sauvegarde du message dans une variable
}

// Fonction dans le cas où un message est reçu
void InterruptionBluetooth(void) {
	char chaine[50];
	lcd_clear(Blue);	//Effacement de l'écran pour afficher les attaques

	// Distinction de cas selon la valeur de MessageRecu
	if (MessageRecu == '2') {
		//Attaque valant 2
		if (mana >= 2) Afficher_Attaque2();	// Si le mana du joueur téléphone est suffisant pour lancer l'attaque alors on lance l'attaque
	}
	if (MessageRecu == '3') {
		//Attaque valant 3
		if (mana >= 3)	Afficher_Attaque3();
	}
	if (MessageRecu == '6') {
		//Attaque valant 6
		if (mana >= 6)	Afficher_Attaque6();
	}
	if (MessageRecu == 's') {
		//Attaques spéciales
		if (mana >= 16){	
			n=sprintf(chaine,"ATTAQUE SPECIALE");
			LCD_write_english_string (30,200,chaine,White,Blue);
			Afficher_AttaqueS();	
		}
	}
	DiminutionMana();	// Le mana du joueur téléphone est diminué avec la valeur de MessageRecu
	AffichageMana();	// Mise à jour de la barre de mana 
}