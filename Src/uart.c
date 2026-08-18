#include "uart.h"
//Uart related RCC	 apb1 pa2 usart2_tx pa3 usart2_rx
#define	USART2EN		(1U<<17)
//USART
#define	CR1_UE			(1U<<13)
#define	CR1_TE			(1U<<3)
#define	CR1_RE			(1U<<2)
#define	APB1CLK			4000000UL
#define	BAUDRT			115200UL
#define	SR_TXE			(1U<<7)

void uart_init(void)
{
	RCC->APB1ENR	|=	USART2EN;
	USART2->BRR		=	(uint32_t)((APB1CLK / BAUDRT) + 0.5);
	USART2->CR1		|=	(CR1_UE | CR1_TE | CR1_RE);
}
void uart_tx_write(int ch)
{
	while(!(USART2->SR & SR_TXE)){}
	USART2->DR	=	(ch & 0xFF);
}
int __io_putchar(int ch)
{
	uart_tx_write(ch);
	return ch;
}
