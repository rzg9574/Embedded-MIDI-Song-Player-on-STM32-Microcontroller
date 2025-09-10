#include "ui.h"

static uint8_t ch = 0;
char mode = 'R';


void EXTI15_10_IRQHandler () {
	HAL_GPIO_EXTI_IRQHandler (B1_Pin);
	if(mode == 'R'){
		mode = 'M';
	}else{
		mode = 'R';
	}

}



void USART2_IRQHandler() {
	if (USART2->ISR & USART_ISR_RXNE) {
		ch = USART2->RDR;
	}

}


void start_ui() {
	init();
	char* starting_string = "***REMOTE MODE ACTIVE***\n\n***REMOTE LED CONTRROL MENU***\nAvailable User Commands\nNEXT – Show next song info\nPLAY – Play the song (LED on)\nPAUSE – Pause the song (LED flash)\nSTOP – Stop the song (LED off)\n\n***REMOTE MODE ACTIVE***";
	char command[6] = {0};
	int command_count = 0;
	char* previous_command = "PLAY";
	int count = 0;

	printf("\n\n%s\n", starting_string);
	ch = 0;
	while(1) {
		if(mode == 'R') {
			if (ch != 0) {
				if ((char)ch == '\n' || (char)ch == '\r'){
					command[command_count] = '\0';
					if (strcmp(command, "NEXT") == 0) {
						next_song();
					}
					else if (strcmp(command, "PLAY") == 0) {
						play();
						previous_command = "PLAY";
					}
					else if (strcmp(command, "PAUSE") == 0) {
						pause();
						previous_command = "PAUSE";
					}
					else if (strcmp(command, "STOP") == 0) {
						stop();
						previous_command = "STOP";
					}
					else if (strcmp(command, "HELP") == 0) {
						printf("\n%s\n", starting_string);
					}
					else {
						printf("\nUnrecognized Command Try Again\n");
					}
					printf("\n");
					memset(command, 0,sizeof(command));
					command_count = 0;

				}
				else if (command_count < 5) {
					command[command_count] = toupper(ch);
					command_count++;

				}
				printf ("%c", ch);
				ch = 0;


			}
			else {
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
			start_manual_ui();
			break;


		}

	}

}




