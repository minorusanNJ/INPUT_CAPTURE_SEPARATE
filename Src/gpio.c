#include "gpio.h"
//GPIO related RCC -- PA
#define 	GPIOAEN			(1U<<0)
//Output compare 			PA5 AF01 TIM2_CH1
#define		MODER_PA5_RESET			~(3U<<(5 * 2))
#define		MODER_PA5_AF	(2U<<(5 * 2))
#define		AFRL_PA5_RESET			~(0xF<<(5 * 4))
#define		AFRL_PA5_AF1	(1U<<(5 * 4))
//Input capture 			PA6 AF02 TIM3_CH1
#define		MODER_PA6_RESET			~(3U<<(6 * 2))
#define		MODER_PA6_AF	(2U<<(6 * 2))
#define		AFRL_PA6_RESET			~(0xF<<(6 * 4))
#define		AFRL_PA6_AF2	(2U<<(6 * 4))
//Uart 						PA2 AF07 Uart2_TX PA3 AF07 Uart2_RX
#define		MODER_PA2_RESET			~(3U<<(2 * 2))
#define		MODER_PA2_AF	(2U<<(2 * 2))
#define		AFRL_PA2_RESET			~(0xF<<(2 * 4))
#define		AFRL_PA2_AF7	(7U<<(2 * 4))
#define		MODER_PA3_RESET			~(3U<<(3 * 2))
#define		MODER_PA3_AF	(2U<<(3 * 2))
#define		AFRL_PA3_RESET			~(0xF<<(3 * 4))
#define		AFRL_PA3_AF7	(7U<<(3 * 4))

void gpio_init(void)
{
	RCC->AHB1ENR	|=	GPIOAEN;
	GPIOA->MODER	&=			(	MODER_PA5_RESET
								&	MODER_PA6_RESET
								&	MODER_PA2_RESET
								&	MODER_PA3_RESET
								);
	GPIOA->MODER	|=	(	MODER_PA5_AF
						| 	MODER_PA6_AF
						|	MODER_PA2_AF
						|	MODER_PA3_AF
						);
	GPIOA->AFR[0]	&=			( 	AFRL_PA5_RESET
								&	AFRL_PA6_RESET
								& 	AFRL_PA2_RESET
								&	AFRL_PA3_RESET
								);
	GPIOA->AFR[0]	|=	(	AFRL_PA5_AF1
						|	AFRL_PA6_AF2
						|	AFRL_PA2_AF7
						|	AFRL_PA3_AF7
						);

}
