#include "stm32f4xx.h"
#include "clk.h"
#include "gpio.h"
#include "uart.h"
#include <stdio.h>

int main(void)
{
	clk_4m_init();
	gpio_init();
	uart_init();

	while(1)
	{
		printf("UART is working\n\r");
	}
}
