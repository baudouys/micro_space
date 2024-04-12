#include "communicationbluetooth.h"

volatile int data_received = 0;
char rx_buffer[BUFFER_SIZE];
int rx_index = 0; 
char MessageRecu;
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
	
	// Autorisation de la transmission de messages
	UART_TxCmd(LPC_UART0,ENABLE);
	// Autorisation des interruptions
	NVIC_EnableIRQ(UART0_IRQn);
	UART_IntConfig(LPC_UART0, UART_INTCFG_RBR,ENABLE);
	
	n=sprintf(chaine,"bluetooth ok");
	LCD_write_english_string (28,28,chaine,White,Blue);
}


void UART0_IRQHandler(void) { // fonction d'interruption pour l'UART0
	messagebluetooth = 1;
	//UART_IntConfig(LPC_UART0, UART_INTCFG_RBR, DISABLE);
	MessageRecu = UART_ReceiveByte(LPC_UART0);
	
}

void InterruptionBluetooth(void) {
	char chaine[50];

	MessageRecu = UART_ReceiveByte(LPC_UART0);
	if (MessageRecu == '2') {
		//attaque random valant 2
		n=sprintf(chaine,"attaque 2");
	  LCD_write_english_string (30,30,chaine,White,Blue);
	}
	if (MessageRecu == '3') {
		//attaque random valant 3
		n=sprintf(chaine,"attaque 3");
	  LCD_write_english_string (30,30,chaine,White,Blue);
	}
	if (MessageRecu == '6') {
		//attaque random valant 6
		n=sprintf(chaine,"attaque 6");
	  LCD_write_english_string (30,30,chaine,White,Blue);
	}
	if (MessageRecu == 's') {
		//attaque random parmis les attaques spéciales
		n=sprintf(chaine,"attaque s");
	  LCD_write_english_string (30,30,chaine,White,Blue);
	}
}