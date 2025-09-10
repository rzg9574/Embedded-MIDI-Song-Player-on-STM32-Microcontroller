#include "GPIO.h"
#include "stm32l4xx.h"
#include "commands.h"
#include "printf.h"
#include "systick.h"
#include "LED.h"
#include <string.h>
#include <stdio.h>

void EXTI9_5_IRQHandler ();


void start_manual_ui();

