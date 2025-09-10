#ifndef HANDLE_PLAYBACK_H
#define HANDLE_PLAYBACK_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "commands.h"
#include "tone.h"

typedef struct Event{
	uint32_t delay;
	uint8_t type;
	uint8_t key;
	uint8_t velocity;
}Event;


void delay_ticks(uint32_t ticks);
uint32_t read_Delay(uint8_t* delay, int* delta_len);
void read_track(unsigned char* track, int track_size);
void play_song (int current_song_num, int tempo, Header* header);
int get_delay();
void read_tempo(unsigned char* current_song, int song_size);
unsigned char* skip_header(unsigned char* current_song, int song_size, int* out_track_size);
int return_tempo();


#endif
