#include "lpc17xx_uart.h"
#include "lpc17xx_pinsel.h"

char MessageRecu ;
int depart ;

// Initialisation de l'uart
void InitUART(){
	
	UART_CFG_Type uartconfig; 
	PINSEL_CFG_Type uartPIN;
	
	// Configuration de l'UART 
	uartconfig.Baud_rate = 38400; 
	uartconfig.Databits = UART_DATABIT_8; 
	uartconfig.Parity = UART_PARITY_NONE;
	uartconfig.Stopbits = UART_STOPBIT_1; 
	
	UART_Init(LPC_UART0, &uartconfig);  // Configuration de l'UART 
	
	// Configuration de P0.2
	
	uartPIN.Portnum = PINSEL_PORT_0;
	uartPIN.Pinnum = PINSEL_PIN_2;
	uartPIN.Funcnum = PINSEL_FUNC_1;
	uartPIN.Pinmode = PINSEL_PINMODE_TRISTATE;
	uartPIN.OpenDrain = PINSEL_PINMODE_NORMAL;
	
	PINSEL_ConfigPin(&uartPIN);
	
	// On configure P0.3
	uartPIN.Pinnum = PINSEL_PIN_3;
	
	PINSEL_ConfigPin(&uartPIN);
	
	// Autorisation de la transmission de messages
	UART_TxCmd(LPC_UART0,ENABLE);
	// Autorisation des interruptions
	NVIC_EnableIRQ(UART0_IRQn);
	UART_IntConfig(LPC_UART0, UART_INTCFG_RBR,ENABLE);
}

void SendString(char *str) {

  int longueur = strlen(str); 
	int i; // It?rateur
	for (i=0; i<longueur; i++){ 
    UART_SendByte(LPC_UART0, str[i]); 
  }
}

void UART0_IRQHandler(void) {
	depart = 1;
	UART_IntConfig(LPC_UART0, UART_INTCFG_RBR, DISABLE);
}

void InterrutpionUART(void) {
	MessageRecu = UART_ReceiveByte(LPC_UART0);
	if (MessageRecu == '2') {
		//attaque random valant 2
	}
	if (MessageRecu == '3') {
		//attaque random valant 3
	}
	if (MessageRecu == '6') {
		//attaque random valant 6
	}
	if (MessageRecu == 's') {
		//attaque random parmis les attaques spéciales
	}
}
