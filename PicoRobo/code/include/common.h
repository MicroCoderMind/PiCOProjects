#ifndef __COMMON__
#define __COMMON__

#define DEBUG_START

#include "pico/stdlib.h"
#include <stdio.h>
#include "hardware/uart.h"
#include "hardware/irq.h"
#include "globaldata.h"
#include "string.h"
#include "hardware/pwm.h"
#include "initialization.h"
#include "transfer.h"
#include "motion.h"

extern void initModule(void);
extern void initPWM(void);

#endif
