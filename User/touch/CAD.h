#ifndef CAD_H
#define CAD_H

#define ADC_CONTROL_REGISTER *(uint32_t *)0x40034000
#define PCOMP *(uint32_t *)0x400FC0C4
#define ADC_INTERRUPT_REGISTER *(uint32_t *)0x4003400C
#define ADC_GLOBAL_DATA_REGISTER *(uint32_t *)0x40034004

void init_ADC(void);
void lecture_ADC(void);

#endif
