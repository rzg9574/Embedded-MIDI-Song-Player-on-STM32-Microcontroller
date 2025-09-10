#include "systick.h"
#include <stdint.h>

struct SysTick {
	uint32_t CSR;
	uint32_t RVR;
	uint32_t CVR;
	uint32_t CALIB;
};

static struct SysTick* timer = (struct SysTick*) 0xE000E010;

// This function is to Initialize SysTick registers
void init_systick()
{
	//one sec => 7999999
	timer->RVR = 79999;// ms

	//sets it so it uses the processor clock
	timer->CSR |= 1 << 2;
	timer->CSR |= 1 << 1; // enable interupt
	timer->CSR |= 1;
}

// This fuction is to create delay using SysTick timer counter
void delay_systick()
{
	for (int i = 0; i < 1; i++) {
		while (!(timer->CSR & (1<< 16)));
	}

}
