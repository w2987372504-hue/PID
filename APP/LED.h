#ifndef __LED_H
#define __LED_H


#include "stm8l15x.h"

void LED_Init(void);
void LED_ALL_ON(void);
void LED_ALL_OFF(void);


void LED_OPEN_ON(void);//µÆopen
void LED_OPEN_OFF(void);

void LED_SHUT_ON(void);//µÆSHUT
void LED_SHUT_OFF(void);

void LED_RUSA_ON(void);//µÆRUSA
void LED_RUSA_OFF(void);

void LED_OPEN1_ON(void);//µÆOPEN1
void LED_OPEN1_OFF(void);

void LED_STOP_ON(void);//µÆSTOP
void LED_STOP_OFF(void);

void LED_SHUT1_ON(void);//µÆSHUT1
void LED_SHUT1_OFF(void);

void LED_AUTO_ON(void);//µÆAUTO
void LED_AUTO_OFF(void);

void LED_MANU_ON(void);//µÆMANU
void LED_MANU_OFF(void);

#endif 