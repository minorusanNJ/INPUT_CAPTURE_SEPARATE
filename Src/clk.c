#include "clk.h"
//Flash access control register
#define	FLASH_ACR_LATENCY_RESET			~(0xF<<0)
//RCC
#define	CR_HSEON				(1U<<16)
#define	CR_RDY					(1U<<17)
#define	CFGR_COMP_RESET			0
#define	CFGR_HPRE_BY2			(8U<<4)
#define	CFGR_SW_HSE				(1U<<0)
#define CFGR_SWS_HSE			(1U<<2)
#define	CR_HSIOFF						~(1U<<0)
void clk_4m_init(void)
{
	FLASH->ACR	&=			FLASH_ACR_LATENCY_RESET;
	RCC->CR		|=	CR_HSEON;
	while(!(RCC->CR & CR_RDY)){}
	RCC->CFGR	=	CFGR_COMP_RESET;
	RCC->CFGR	|=	(	CFGR_HPRE_BY2
					|	CFGR_SW_HSE	);
	while(!(RCC->CFGR & CFGR_SWS_HSE)){}
	RCC->CR		&=			CR_HSIOFF;



}
