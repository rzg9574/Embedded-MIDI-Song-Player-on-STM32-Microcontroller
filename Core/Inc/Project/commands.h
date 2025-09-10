#ifndef COMMANDS_H
#define COMMANDS_H

#define NUMBEROFSONGS (5)
#define MAXCHUNKTYPE (4)

#include "LED.h"
#include "song.h"


#include "util.h"
#include <string.h>
#include <stdio.h>
#include <stdint.h>

typedef struct Header {
	char chunk_type [MAXCHUNKTYPE];
	uint32_t lenght;
	uint16_t format;
	uint16_t ntracks;
	uint16_t divison;
}Header;

#include "handle_playback.h"

#include "printf.h"
#include <ctype.h>


void next_song();

void play();

void pause();

void stop();

#endif



