#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// we're on a little-endian PC so i'm not worrying about that

typedef struct Wave8bit
{
	char chunk_id[4];
	uint32_t chunk_size;
	char format[4];

	char fmt_chunk_id[4];
	uint32_t fmt_chunk_size;
	uint16_t fmt_audio_format;
	uint16_t fmt_num_channels;
	uint32_t fmt_sample_rate;
	uint32_t fmt_byte_rate;
	uint16_t fmt_block_align;
	uint16_t fmt_bits_per_sample;

	char data_chunk_id[4];
	uint32_t data_chunk_size;

} Wave8Bit;

static void write_16bit_pcm_mono_wave(char* path, size_t sample_count, uint16_t* samples)
{
	Wave8Bit wave = {
		.chunk_id = {'R', 'I', 'F', 'F'},
		.chunk_size = 36 + sample_count * sizeof(uint16_t),
		.format = {'W', 'A', 'V', 'E'},

		.fmt_chunk_id = {'f', 'm', 't', ' '},
		.fmt_chunk_size = 16,
		.fmt_audio_format = 1,
		.fmt_num_channels = 1,
		.fmt_sample_rate = 44100,
		.fmt_byte_rate = 44100 * 1 * 16/8,
		.fmt_block_align = 1 * 16/8,
		.fmt_bits_per_sample = 16,

		.data_chunk_id = {'d', 'a', 't', 'a'},
		.data_chunk_size = sample_count * sizeof(uint16_t)
	};


	FILE* f = fopen(path, "wb");
	if (!f)
	{
		printf("Unable to open file for writing: '%s'\n", path);
		return;
	}
	fwrite(&wave, sizeof(Wave8Bit), 1, f);
	fwrite(samples, sizeof(uint16_t), sample_count, f);
	fclose(f);
}

static char* message;
static size_t message_size = 0;

// use a slightly different bit period than what real equipment uses
// please don't generate real SAME headers and tails
static const double bit_period = 0.00196;
static const int cycles_mark = 3;
static const int cycles_space = 4;
	
static uint16_t process_signal(size_t sample, uint32_t sample_rate)
{
	const double freq_mark = cycles_mark / bit_period;
	const double freq_space = cycles_space / bit_period;
	
	double seconds = sample / (double)sample_rate;
	double secrads = seconds * 3.1415926535 * 2;
	size_t current_bit = seconds / bit_period;
	size_t current_byte = current_bit / 8;
	if (current_byte >= message_size)
		return 0.0;
	
	bool is_mark = message[current_byte] & (1 << (current_bit % 8));
	double polar_signal;
	if (!is_mark)
		polar_signal = sin(secrads * freq_mark);
	else
		polar_signal = sin(secrads * freq_space);

	return (uint16_t)(polar_signal * 32768);
}

int main(void)
{
	message = "\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB\xAB;FAKE alert. it's really fake. How about that? Checkmate FCC.";
	message_size = strlen(message);

	double duration = bit_period * 8 * message_size;
	size_t sample_count = (size_t)(44100 * duration);
	uint16_t* samples = malloc(sizeof(uint16_t) * sample_count);


	for (size_t i = 0; i < sample_count; i++)
	{
		samples[i] = process_signal(i, 44100);
	}
	write_16bit_pcm_mono_wave("whoa.wav", sample_count, samples);
	
	free(samples);
	return 0;
}
