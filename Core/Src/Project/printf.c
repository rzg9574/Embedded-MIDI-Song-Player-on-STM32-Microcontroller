#include "printf.h"

static char buffer [200];

int putchar (int ch) {
    USART_Write (USART2, (uint8_t*)&ch, 1);
    return 1;
}

int puts (const char* string) {
	int count = 0;
	while (*string) {
		USART_Write (USART2, (uint8_t*)string, 1);
		count++;
		string++;
	}
	USART_Write (USART2, (uint8_t*)"\r\n", 2);
	return count;

}

int printf (const char *format, ...) {
	va_list aptr;
	char* letters = buffer;

	va_start(aptr, format);
	vsprintf(buffer, format, aptr);
	va_end(aptr);

	int count = 0;
	while (*letters) {
		if (*letters == '\n') {
			USART_Write (USART2, (uint8_t*)"\r", 1);
			count++;
		}
		USART_Write (USART2, (uint8_t*)letters, 1);
		count++;
		letters++;
	}

	return count;

}
