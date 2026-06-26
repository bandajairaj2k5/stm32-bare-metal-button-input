#include<stdint.h>
#define RCC_AHB1ENR *((volatile uint32_t*)0x40023830)
#define GPIOA_MODER *((volatile uint32_t*)0x40020000)
#define GPIOA_PUPDR *((volatile uint32_t*)0x4002000C)
#define GPIOA_IDR *((volatile uint32_t*)0x40020010)
#define GPIOC_MODER *((volatile uint32_t*)0x40020800)
#define GPIOC_ODR *((volatile uint32_t*)0x40020814)
int main(void){
    RCC_AHB1ENR |=  (1 << 0) | (1 << 2);
    GPIOC_MODER &= ~(0x3 << 26);
    GPIOC_MODER |= (0x1 << 26);
    GPIOA_MODER &= ~(0x3 << 0);
    GPIOA_PUPDR &= ~(0x3 << 0);
    GPIOA_PUPDR |= (0x1 << 0);
while(1){
    if(GPIOA_IDR & (1<< 0))
    {
            GPIOC_ODR |= (1 << 13);
    }
    else{
        GPIOC_ODR &= ~(1 << 13);
    }
}
}
