#include "led.h"

#define GPIOCEN (1U << 2)  

void led_init(void)
{
	/* enable clock to GPIOC because it has the LED on board */
	/* make GPIOC pin 6 as output mode */

	RCC->AHB2ENR |= GPIOCEN; // enable peripheral clock for GPIOC

	GPIOC->MODER |= (1U << 12); // enable the output mode for pin6 of GPIOC using moder register
	GPIOC->MODER &= ~(1U << 13);

}

void led_on(void)
{
	GPIOC->BSRR = (1U << 6); 
}

void led_off(void)
{
	GPIOC->BSRR = (1U << (6 + 16));
}
