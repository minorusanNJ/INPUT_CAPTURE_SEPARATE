#include "out_comp.h"
//RCC
#define	TIM2EN			(1U<<0)
//TIM2
#define	CR1_CEN			(1U<<0)
#define	PSCV			3999
#define	ARRV			999
#define	CCR1V			500
#define	CCMR1_OC1M_RST			~(7U<<4)
#define	CCMR1_OC1M		(3U<<4)  //LD2 BLINK
#define CCER_CC1E		(1U<<0)

void tim2_output_compare_init(void)
{
	RCC->APB1ENR	|=	TIM2EN;
	TIM2->CR1		=	0;
	//TIM2->SR		 =	 0; SRも使う場合
	TIM2->CR1		|=	CR1_CEN;
	TIM2->ARR		=	ARRV;
	TIM2->PSC		=	PSCV;
	TIM2->CCR1		=	CCR1V;
	TIM2->CCMR1		&=			CCMR1_OC1M_RST;
	TIM2->CCMR1		|=	CCMR1_OC1M;
	TIM2->CCER		|=	CCER_CC1E;
}
