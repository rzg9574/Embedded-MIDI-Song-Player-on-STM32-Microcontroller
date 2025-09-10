// main.c with demo
// Updated and refactored Larry Kiser copyright 2021


// include project specific header files
#include "error_handler.h"
#include "SysClock.h"
#include "LED.h"
#include "UART.h"
#include "demo.h"
#include "ui.h"


int main(void){

	// initialization code
	System_Clock_Init(); // set System Clock = 80 MHzZ
	LED_Init();
	UART2_Init();
	init_systick ();
	GPIO_Init ();
	HAL_Init();
	DAC_Init();
	DAC_Start();
	//activity10();
	start_ui();

//	DAC_Init();
//	DAC_Start();



	//activity12(1);
}

