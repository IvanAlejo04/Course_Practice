#include "usart.h"

#define usart_ker_ck_pres 16000000 // running on HSI by default not until we configure the RCC to 
#define usart_baudrate 115200

static void set_baud_rate(uint32_t baudrate, uint32_t clk);
static int bd_calc(uint32_t baudrate, uint32_t clk);

void usart_init(void)
{

	/* Enable clock access to GPIOA */
	RCC->AHB2ENR |= (1U << 0);

	/* Set PA2 mode to alternate function mode */
	/* 0b10 alternate function mode */
	GPIOA->MODER |= (1U << 5);
	GPIOA->MODER &= ~(1U << 4);

	/* Set alternate function type to AF7 (UART2_TX) */
	/* GPIO A2 = USART2 TX A3 = USART2 RX */
	/* 0111: AF7 */
	/* A2 BIT 8-11 */
	/* A3 BIT 12-15 */
	GPIOA->AFR[0] |= (1U << 8);
	GPIOA->AFR[0] |= (1U << 9);
	GPIOA->AFR[0] |= (1U << 10);
	GPIOA->AFR[0] &= ~(1U << 11);

	GPIOA->AFR[0] |= (1U << 12);
	GPIOA->AFR[0] |= (1U << 13);
	GPIOA->AFR[0] |= (1U << 14);
	GPIOA->AFR[0] &= ~(1U << 15);

	/* Enable clock access to UART */
	RCC->APB1ENR1 |= (1U << 17);

	/* Configure baudrate */
	set_baud_rate(usart_baudrate, usart_ker_ck_pres);

	/* Configure transfer direction */
	USART2->CR1 = (1U << 3); // USART Transmit enable

	/* Enable UART module */
	USART2->CR1 |= (1U << 0); // USART enable as per ST reference manual that configuring baudrate must be done befoe enabling the USART peripheral

}

static void set_baud_rate(uint32_t baudrate, uint32_t clk)
{
	USART2->BRR = bd_calc(baudrate, clk);
}

static int bd_calc(uint32_t baudrate, uint32_t clk)
{
	return (clk + (baudrate / 2U)) / baudrate;
}

void usart_write(uint8_t data)
{

	/* check TXE or the TX EMPTY bit on the USARTx_ISR [alt], 0 not empty 1 if empty (I wont enable fifo mode at*/
	while(!((USART2->ISR >> 7) & 0x1)); // loop if the bit7 of ISR is 0 (this means the TXD is not empty yet
	
	/* put data to USART2_TDR*/
	USART2->TXE = data;
	
}



