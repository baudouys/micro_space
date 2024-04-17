#include "CAD.h"
#include "lpc17xx_adc.h"

extern Bool Capteur_moisissure_n;

void initialisation_CAD(){
	ADC_Init(LPC_ADC,1000); // On allume le CAD
	ADC_IntConfig(LPC_ADC,ADC_ADINTEN0,1); // On l'autorise a faire des interruptions
	NVIC_EnableIRQ(ADC_IRQn);
}

void lecture_CAD(){
  ADC_StartCmd(LPC_ADC,ADC_START_NOW); // Lancement du convertisseur analogique numérique
}

void ADC_IRQHandler(void){
	uint16_t valeur;
	valeur = ADC_GlobalGetData(LPC_ADC);
	valeur = ADC_ChannelGetData(LPC_ADC,0); // On recupere la valeur lue
	if(valeur == 0){Capteur_moisissure_n = FALSE;}
	else{Capteur_moisissure_n = TRUE;}
}
