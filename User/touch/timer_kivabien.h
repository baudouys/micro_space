#ifndef TIMER_KIVABIEN_H
#define TIMER_KIVABIEN_H

#define ADC_CONTROL_REGISTER *(uint32_t *)0x40034000
#define ADC_GLOBAL_DATA_REGISTER *(uint32_t *)0x40034004
#define MATCH21 *(uint32_t *)0x4009001C // Pointeur vers le registre qui contient la valeur de match du timer 2 channel 1
#define TEMP_MS_CAPTEUR 10
#define TEMP_MS_MANA 300

void initialisation_timer(void);
void TIMER2_IRQHandler(void);
void TIMER3_IRQHandler(void);

#endif
