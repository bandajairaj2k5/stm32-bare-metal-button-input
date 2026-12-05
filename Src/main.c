#include <stdint.h>

/* RM0383: RCC AHB1 peripheral clock enable register (RCC_AHB1ENR) */
#define RCC_AHB1ENR         (*((volatile uint32_t *)0x40023830UL))
#define RCC_AHB1ENR_GPIOAEN (1UL << 0)
#define RCC_AHB1ENR_GPIOCEN (1UL << 2)

/* RM0383: GPIO port A registers (GPIOA_MODER, GPIOA_PUPDR, GPIOA_IDR) */
#define GPIOA_MODER         (*((volatile uint32_t *)0x40020000UL))
#define GPIOA_PUPDR         (*((volatile uint32_t *)0x4002000CUL))
#define GPIOA_IDR           (*((volatile uint32_t *)0x40020010UL))
#define GPIO_MODER_PA0_MASK (0x3UL << 0)
#define GPIO_PUPDR_PA0_MASK (0x3UL << 0)
#define GPIO_PUPDR_PA0_PU   (0x1UL << 0)
#define GPIO_IDR_PA0        (1UL << 0)

/* RM0383: GPIO port C registers (GPIOC_MODER, GPIOC_ODR) */
#define GPIOC_MODER         (*((volatile uint32_t *)0x40020800UL))
#define GPIOC_ODR           (*((volatile uint32_t *)0x40020814UL))
#define GPIO_MODER_PC13_MASK (0x3UL << 26)
#define GPIO_MODER_PC13_OUT  (0x1UL << 26)
#define GPIO_ODR_PC13        (1UL << 13)

int main(void)
{
    /* Enable GPIOA and GPIOC clocks (RM0383: RCC_AHB1ENR) */
    RCC_AHB1ENR |= (RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN);

    /* Configure PC13 as general-purpose output (RM0383: GPIOC_MODER) */
    GPIOC_MODER &= ~GPIO_MODER_PC13_MASK;
    GPIOC_MODER |= GPIO_MODER_PC13_OUT;

    /* Configure PA0 as input with internal pull-up (RM0383: GPIOA_MODER, GPIOA_PUPDR) */
    GPIOA_MODER &= ~GPIO_MODER_PA0_MASK;
    GPIOA_PUPDR &= ~GPIO_PUPDR_PA0_MASK;
    GPIOA_PUPDR |= GPIO_PUPDR_PA0_PU;

    while (1)
    {
        /* Mirror PA0 input state onto PC13 output (RM0383: GPIOA_IDR, GPIOC_ODR) */
        if (GPIOA_IDR & GPIO_IDR_PA0)
        {
            GPIOC_ODR |= GPIO_ODR_PC13;
        }
        else
        {
            GPIOC_ODR &= ~GPIO_ODR_PC13;
        }
    }
}
