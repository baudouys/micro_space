#include "CAD.h"
#include "lpc17xx_adc.h"
#include "lpc_types.h"
#include "global.h" // fichier contenant toutes les déclarations de variables globales

void initialisation_CAD(){
	ADC_Init(LPC_ADC,94); // On allume le CAD
	ADC_ChannelCmd(LPC_ADC,1,ENABLE);
	ADC_IntConfig(LPC_ADC,ADC_ADINTEN1,ENABLE); // On configure les interruptions
	NVIC_EnableIRQ(ADC_IRQn); // On l'autorise a faire des interruptions
}

void lecture_CAD(){
  ADC_StartCmd(LPC_ADC,ADC_START_NOW); // Lancement du convertisseur analogique numérique
}

void ADC_IRQHandler(){
	uint16_t valeur;
	valeur = ADC_GlobalGetData(LPC_ADC);
	valeur = ADC_ChannelGetData(LPC_ADC,1); // On recupere la valeur lue
	if(valeur < 400){Capteur_moisissure_n = FALSE;}
	else{Capteur_moisissure_n = TRUE;}
}
