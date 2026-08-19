#include "out_comp.h"
#include "stm32f4xx.h"
#include "clk.h"
#include "gpio.h"
#include "uart.h"
#include <stdio.h>
#include "inp_cap.h"

uint32_t capture 	= 0;
uint32_t TIM2_CNT 	= 0;
uint32_t TIM2_CCR1 	= 0;
uint32_t TIM3_CNT 	= 0;
int pout = 0;

int main(void)
{
	clk_4m_init();
	gpio_init();
	uart_init();
	tim2_output_compare_init();
	tim3_input_capture_init();

	while(1)
	{
		if(pout)
		{
			printf(
			            "TIM2 CNT=%lu  TIM2 CCR1=%lu  "
			            "TIM3 CNT=%lu  TIM3 CCR1=%lu\r\n",
			            (unsigned long)TIM2_CNT,
			            (unsigned long)TIM2_CCR1,
			            (unsigned long)TIM3_CNT,
			            (unsigned long)capture
			        );
			pout = 0;
		}
		//printf("UART is working\n\r");
	}
}

void TIM3_IRQHandler(void)
{
	if(TIM3->SR & SR_CC1IF)
	{
		capture 	= 	TIM3->CCR1;
		TIM2_CNT 	=	TIM2->CNT;
		TIM2_CCR1	=	TIM2->CCR1;
		TIM3_CNT	=	TIM3->CNT;
		pout 		=	1;
		TIM3->SR &=		~SR_CC1IF;
	}
}
