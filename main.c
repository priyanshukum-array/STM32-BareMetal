#include "stm32f411xe.h"
//button at PC13
//button at PA5
#define GPIOAEN (1U<<0)
#define GPIOCEN (1U<<2)

#define PIN5 (1U<<5)
#define PIN13 (1U<<13)

#define LED_PIN (PIN5)
#define BUT_PIN (PIN13)

int main(void){
    RCC->AHB1ENR |=GPIOAEN;
    RCC->AHB1ENR |=GPIOCEN;

    GPIOA->MODER |=(1U<<10);
    GPIOA->MODER&=~(1U<<11);

    GPIOC->MODER&=~(1U<<26);
    GPIOC->MODER&=~(1U<<27);
    while(1){
        if(GPIOC->IDR & BUT_PIN){
            GPIOA->BSRR=PIN5;
        }
        else{
            GPIOA->BSRR=(1U<<21);//TURN OF LED 
        } 
    }
}
