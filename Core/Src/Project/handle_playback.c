#include "handle_playback.h"

struct Event events[300];
struct Header* ptr_head;
int total_events = 0;
int total_delay = 0;
int tempo = 0;
uint32_t ms_ticks = 0;

void delay_ticks(uint32_t ticks) {
    uint32_t start = ms_ticks;
    while ((ms_ticks - start) < ticks);
}



void read_track(unsigned char* track, int track_size) {
    total_events = 0;
    int index = 0;
    uint8_t running_status = 0;

    while (index < track_size) {
        int delta_len = 0;
        uint32_t delay = read_Delay(&track[index], &delta_len);
        index += delta_len;
        uint8_t status = track[index];

        if (status == 0xFF) {
            index++;
            int len_len = 0;
            uint32_t meta_length = read_Delay(&track[index], &len_len);
            index += len_len + meta_length;
            continue;
        }

        if ((status & 0x80) == 0x80) {
            running_status = status;
            index++;
        } else {
            status = running_status;
        }

        if ((status & 0xF0) == 0x90 || (status & 0xF0) == 0x80) {
            uint8_t key = track[index++];
            uint8_t velocity = track[index++];

            if ((status & 0xF0) == 0x90 && velocity == 0) {
                status = 0x80;
            }

            events[total_events].delay = delay;
            events[total_events].type = status;
            events[total_events].key = key;
            events[total_events].velocity = velocity;
            total_events++;
        }
        else if ((status & 0xF0) == 0xC0 || (status & 0xF0) == 0xD0) {
            index += 1;
        }
        else if ((status & 0xF0) == 0xB0 || (status & 0xF0) == 0xE0) {
            index += 2;
        }else {
            index++;
        }


    }
}

uint32_t read_Delay(uint8_t* delay, int* delta_len) {
    uint32_t result = 0;
    *delta_len = 0;

    while (delay[*delta_len] & 0x80) {
        result = (result << 7) | (delay[*delta_len] & 0x7F);
        (*delta_len)++;
    }

    result = (result << 7) | (delay[*delta_len] & 0x7F);
    (*delta_len)++;
    return result;
}

void play_song(int current_song_num, int tempo, Header* header) {
    DAC_Init();
    DAC_Start();

    uint16_t division = convert_to_uint16((uint8_t*)&header->divison);
    int systickTicks = (tempo / division / 250)*5;
    total_delay = 0;

    for (int i = 0; i < total_events; i++) {
        uint32_t delay = events[i].delay * systickTicks;
        if (delay < 10) delay = 1;

        // Handle Note On with velocity
        if ((events[i].type & 0xF0) == 0x90 && events[i].velocity > 0) {
            add_tone(events[i].key, events[i].velocity);
            reset_counter();
			uint32_t play_time = delay < 20 ? 20 : delay;
			while (get_counter() < play_time) play_tones();
			remove_tone(events[i].key);
            // Play the tone immediately so it doesn't appear silent for the first tick
            play_tones();
        }
        // Handle Note Off or Note On with velocity == 0
        else if ((events[i].type & 0xF0) == 0x80 ||
                 ((events[i].type & 0xF0) == 0x90 && events[i].velocity == 0)) {
            remove_tone(events[i].key);

            play_tones();
        }

        // Now delay for the computed ticks continuing to play tones
        reset_counter();
        while (get_counter() < delay) {
            play_tones();
        }

        total_delay += delay;
    }
}

int get_delay(){
    return total_delay;
}

void read_tempo(unsigned char* current_song, int song_size) {
    for (int i = 0; i < song_size; i++){
        if (current_song[i] == 0xFF && current_song[i+1] == 0x51){
            int temp = ((current_song[i + 3]<<16) | (current_song[i+4]<<8) | (current_song[i+5]));
            tempo = temp;
            break;
        }
    }
}

void parse_header(unsigned char* song_data) {
    if (!(song_data[0] == 'M' && song_data[1] == 'T' && song_data[2] == 'h' && song_data[3] == 'd')) {
        printf("Invalid header\n");
        return;
    }

    uint16_t format = (song_data[8] << 8) | song_data[9];
    uint16_t ntracks = (song_data[10] << 8) | song_data[11];
    uint16_t division = (song_data[12] << 8) | song_data[13];;

    static Header local_head;
    local_head.format = format;
    local_head.ntracks = ntracks;
    local_head.divison = division;
    ptr_head = &local_head;
}

unsigned char* skip_header(unsigned char* current_song, int song_size, int* out_track_size) {
	parse_header(current_song);

	int mtrk_count = 0;

	for (int i = 14; i < song_size - 8;) {
		if (current_song[i] == 'M' && current_song[i+1] == 'T' &&
			current_song[i+2] == 'r' && current_song[i+3] == 'k') {

			printf("Found MTrk at offset %d (count=%d)\n", i, mtrk_count);

			uint32_t size = (current_song[i+4] << 24) |
							(current_song[i+5] << 16) |
							(current_song[i+6] << 8) |
							current_song[i+7];

			if ((ptr_head->format == 1 && mtrk_count == 1) || (ptr_head->format != 1 && mtrk_count == 0)) {
				*out_track_size = size;
				printf("Track starts at offset %d: %02X %02X %02X %02X\n", i + 8, current_song[i + 8], current_song[i + 9], current_song[i + 10], current_song[i + 11]);
				return &current_song[i + 8];
			}

			i += 8 + size;
			mtrk_count++;
		} else {
			i++;
		}
	}

	*out_track_size = 0;
	return NULL;
}

int return_tempo() {
    return tempo;
}


