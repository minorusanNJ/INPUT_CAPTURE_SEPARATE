#ifndef __INP_CAP_H__
#define __INP_CAP_H__

#include "stm32f4xx.h"

#define SR_CC1IF		(1U<<1)

void tim3_input_capture_init(void);

#endif
