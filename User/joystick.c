#include "lpc17xx_gpio.h"
#include "global.h"



#define APPUYE 0
#define NON_APPUYE 1

void Update_Joystick(){

	int port1 = GPIO_ReadValue(1);
	int port2 = GPIO_ReadValue(2);
	
	if((port1 & (1<<21)) == APPUYE){
		Etat_joystick = D;
	}
	else if((port1 & (1<<20)) == APPUYE){
		Etat_joystick = CTR;
	}
	else if((port2 & (1<<8)) == APPUYE){
		Etat_joystick = A;
	}
	else if((port2 & (1<<12)) == APPUYE){
		Etat_joystick = B;
	}
	else if((port2 & (1<<13)) == APPUYE){
		Etat_joystick = C;
	}
	else {
		Etat_joystick = RAS;
	}
}





