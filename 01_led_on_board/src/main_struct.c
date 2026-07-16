#include <stdint.h>

#define periph_base   (0x40000000UL)
// the gpioa has address from 0x4002 0000 - 0x4002 03FF . so we can crete an offset in periph_base
#define AHB1_periph_offset (0x00020000UL)
#define AHB1_periph_base (periph_base + AHB1_periph_offset)
//for GPIOA
#define GPIOA_offset (0x0000U)
#define GPIOA_base (GPIOA_offset+AHB1_periph_offset)
//for RCC
#define RCC_offset (0x3800UL)
#define RCC_base (AHB1_periph_base+RCC_offset)//RCC itself has many registers like for clk of  A etc

//now filling registers 
//first enableing the clock 
//#define AHB1EN_R_offset (0x30UL)
//#define RCC_AHB1EN_R (*(volatile unsigned int *)(AHB1EN_R_offset+RCC_base))
//setting the value in the register 
#define GPIOAEN (1U<<0)
//RCC AHB1 peripheral clock enable register (RCC_AHB1ENR)

// now configuring pins of ports as output or input 
//#define MODE_R_OFFSET (0x0UL) //offset add is 0x00
//#define GPIOA_MODE_R (*(volatile unsigned int *)(MODE_R_OFFSET+GPIOA_base))


//setting ouput values (output data register)
//offset 0x14
//#define OD_R_OFFSET (0x14UL)
//#define GPIOA_OD_R (*(volatile unsigned int *)(OD_R_OFFSET+GPIOA_base))
#define PIN5 (1U<<5)
#define LED_PIN (PIN5)

#define __IO (volatile)

typedef struct
{   
    volatile uint32_t DUMMY[12];   
    volatile uint32_t AHB1ENR;        /*!< RCC AHB1 peripheral clock enable register */
    
} RCC_TypeDef;

typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t DUMMY[4];
    volatile uint32_t ODR;
} GPIO_TypeDef;

#define RCC ((RCC_TypeDef *)RCC_base)
#define GPIOA ((GPIO_TypeDef *)GPIOA_base)

int main (void){
    //enable clk to GPIOA
    //RCC_AHB1EN_R |=GPIOAEN;
    RCC->AHB1ENR |=GPIOAEN;
    //set PA5 as output
    //GPIOA_MODE_R |= (1U<<10);//setting 10 th bit to 1
    //GPIOA_MODE_R &= ~(1U<<11);//setting 11 th bit to 0
    GPIOA->MODER |=(1U<<10);
    GPIOA->MODER &=~(1U<<11);
    while(1){
        //set PA5 as high 
        //GPIOA_OD_R |= LED_PIN;

        //to toggle led 
        //GPIOA_OD_R ^= LED_PIN; // this toggles led b/w on off
        GPIOA ->ODR ^=LED_PIN;
        for (int i=0;i<1000000;i++){}//delay 
    }
}