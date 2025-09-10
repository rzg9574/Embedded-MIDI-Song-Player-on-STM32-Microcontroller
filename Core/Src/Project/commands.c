#include "commands.h"
int next_count = 0;
song current_song;


typedef struct{
	char songTitle[256];
	char copyright[256];
	uint32_t tempo;
}Song_Info;


void next_song() {
	song song = get_song(next_count);
	current_song = song;
	Header* midi_header;
	midi_header = (Header*) song.p_song;
	printf("\nChunk type: %s\n", midi_header->chunk_type);
	printf("Length: %lu\n", convert_to_uint32((uint8_t*)&midi_header->lenght));
	printf("Format: %d\n", convert_to_uint16((uint8_t*)&midi_header->format));
	printf("Number of Tracks: %d\n", convert_to_uint16((uint8_t*)&midi_header->ntracks));
	printf("Division: %d\n", convert_to_uint16((uint8_t*)&midi_header->divison));

	parse_song(song.p_song, song.size);
	next_count++;
	if (next_count == NUMBEROFSONGS) {
		next_count = 0;
	}
}



void play() {
	if(next_count == 0) {
		song song = get_song(next_count);
		current_song = song;
		next_count++;
	}
	int track_size = 0;
	Header* header;
	header = (Header*) current_song.p_song;
	unsigned char* track_info = skip_header(current_song.p_song, current_song.size, &track_size);
	if (track_info == NULL) {
	    printf("TRACK NULL\n");
	    return;
	}
	printf("Track size: %d\n", track_size);
	printf("Track starts at: %02X %02X %02X %02X\n", track_info[0], track_info[1], track_info[2], track_info[3]);
	read_tempo(current_song.p_song, current_song.size);//create tone array
	LED_On();			//turns on led
	int tempo = return_tempo();
	read_track(track_info, track_size);
	play_song(next_count, tempo, header);


}

void pause() {
	LED_Toggle();

}

void stop() {
	LED_Off();

}
