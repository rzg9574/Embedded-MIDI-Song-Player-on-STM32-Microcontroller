#include <stdio.h>
#include <stdint.h>
#include "systick.h"
#include "UART.h"
#include "GPIO.h"
#include "stm32l4xx.h"
uint16_t convert_to_uint16 (uint8_t* p_value);

uint32_t convert_to_uint24 (uint8_t* p_value);

uint32_t convert_to_uint32 (uint8_t* p_value);

uint8_t read_and_print ();

char* read_line ();

void init();


