/*
 * timbase.c
 *
 *  Created on: Dec 17, 2026
 *      Author: Ivan
 */

#include "timbase.h"

#define CLK 16000000 // clock
#define CTRL_EN (1U << 0) // systick enable
#define SYS_INT_EN (1U << 1) // systic interrupt enable
#define CLK_SRC (1U << 2) // clk source

void timbase_init(void)
{

	/* set reload val */
	Systick->LOAD = CLK - 1;

	/* val reg set to 0 */
	Systick->VAL = 0;

	/* set clck source */
	Systick->CTRL |= CLK_SRC;

	/* enable interrupt */
	Systick->CTRL |= SYS_INT_EN;

	/* enable systick */
	Systick->CTRL |= CLK_SRC;
}
