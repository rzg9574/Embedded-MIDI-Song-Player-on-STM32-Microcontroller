#include "util.h"

uint16_t convert_to_uint16 (uint8_t* p_value) {
	uint16_t value = (p_value[0] << 8) | p_value[1];
	return value;

}

uint32_t convert_to_uint24 (uint8_t* p_value) {
	uint32_t value = (p_value[0] << 16) | (p_value[1] << 8) | p_value[2];
	return value;
}


uint32_t convert_to_uint32 (uint8_t* p_value) {
	uint32_t value = (p_value[0] << 24) | (p_value[1] << 16) | (p_value[2] << 8) | p_value[3];
	return value;

}

uint8_t read_and_print () {
	uint8_t ch = USART_Read_Nonblocking(USART2);
	if (ch != 0) {
		printf("%c", ch);
		return ch;
	}
	return ch;
}

// Echo the characters read
char* read_line () {
	static char COMMAND[32];
	int i = 0;
	uint8_t ch  = USART_Read_Nonblocking(USART2);
    if(ch != 0) {
    	if (ch == '\r') {
    		return COMMAND;
    	}

        COMMAND [i] = (char)ch;
        i++;
    }

    return 0;
}

void init() {

}





