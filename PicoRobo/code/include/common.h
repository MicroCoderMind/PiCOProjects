#ifndef __COMMON__
#define __COMMON__

#define __FUNCTION__

#include "pico/stdlib.h"
#include <stdio.h>
#include "hardware/uart.h"
#include "hardware/gpio.h"
#include "hardware/irq.h"
#include "globaldata.h"
#include "string.h"
#include "hardware/pwm.h"
#include "initialization.h"
#include "interrupts.h"
#include "transfer.h"
#include "motion.h"
#include "motorControls.h"
#include "sensors.h"
#include "ledFunctionality.h"

extern void initModule(void);
extern void operation(void);

#endif
