#include "inp_cap.h"
//RCC
#define	TIM3EN			(1U<<1)
//TIM3
#define	CR1_CEN			(1U<<0)
#define	PSCV			3999
#define	ARRV			0xFFFF;
#define	CCMR1_CC1S_RST			~(3U<<0)
#define	CCMR1_CC1S		(1U<<0)
#define CCMR1_IC1F				~(0xFU<<4)
#define	CCMR1_IC1PSC			~(3U<<2)
#define CCER_CC1P				~(1U<<0)
#define CCER_CC1NP				~(3U<<0)
//CC1P = CC1NP = 0: 立ち上がり
#define CCER_CC1E		(1U<<0)
#define DIER_CC1IE		(1U<<1)//割り込み

void tim3_input_capture_init(void)
{
	RCC->APB1ENR	|=	TIM3EN;
	TIM3->CR1		=	0;
	TIM3->ARR		=	ARRV;
	TIM3->PSC		=	PSCV;
	TIM3->CCMR1		&=			(	CCMR1_CC1S_RST
								&	CCMR1_IC1F
								&	CCMR1_IC1PSC
								);
	TIM3->CCMR1		|=	CCMR1_CC1S;
	TIM3->CCER		&=			(	CCER_CC1P
								&	CCER_CC1NP
								);
	TIM3->CCER		|=	CCER_CC1E;
	TIM3->SR		=	0;
	TIM3->DIER		|=	DIER_CC1IE;
	NVIC_EnableIRQ(TIM3_IRQn);
	TIM3->CR1		|=	CR1_CEN;
}
