#include "manual_mode.h"
#include "ui.h"

static uint8_t state = 0;
extern char mode;

void EXTI9_5_IRQHandler () {
    HAL_GPIO_EXTI_IRQHandler (S1_Pin);
	if (mode == 'M'){
		state++;

	}


}

void start_manual_ui() {
	char* string = "\n***MANUAL OVERRIDE MODE ACTIVE***\n\n***REMOTE LED CONTRROL MENU***\nAvailable User Commands\nNEXT – Show next song info\nPLAY – Play the song (LED on)\nPAUSE – Pause the song (LED flash)\nSTOP – Stop the song (LED off)\n\n***MANUAL OVERRIDE MODE ACTIVE***";
	printf("\n\n%s\n", string);
	int duration = 0;
	int count = 0;
	char* toggle = "pause";
	char* previous_command = "STOP";
	while(1){
		if (mode == 'M'){
			if (state != 0){
				duration++;
				delay_systick();
				if (state == 1) {
					if (duration >= 10000) {
						// If it was held for at least 1 second
						stop();
						previous_command = "STOP";
						state = 0;
						duration = 0;

					}// Wait for 1ms before checking again
				}else if (state == 2) {
					if (duration >= 5000) {
						if (strcmp(toggle, "play") == 0){
							toggle = "pause";
							pause();
							previous_command = "PAUSE";
						}else {
							toggle = "play";
							play();
							previous_command = "PLAY";

						}
						state = 0;
						duration = 0;
					}

				}else if (state == 4){

						next_song();
						state = 0;
						duration = 0;
				}else if (state > 4) {
					state = 0;
					duration = 0;
				}
			}else {
				if (strcmp(previous_command, "PAUSE") == 0) {
					count++;
					delay_systick();
					if (count == 10000) {
						LED_Toggle();
						count = 0;
					}
				}
				else {
					stop();
				}
			}

		}else {
			start_ui();
			break;
		}
	}
}
