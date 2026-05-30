#include "audio.h"
#include "common.h"

#include <ctype.h>
#include <dirent.h>
#include <getopt.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>

int main()
{
    struct audio_data audio;
    memset(&audio, 0, sizeof(audio));

    audio.format = -1;
    audio.rate = 0;
    audio.samples_counter = 0;
    audio.channels = 2;
    audio.IEEE_FLOAT = 0;
    audio.autoconnect = 0;

    audio.input_buffer_size = BUFFER_SIZE * audio.channels;
    audio.cava_buffer_size = 16384; // this is the size at rates of 44100 or 48k, will be
                                    // adjusted later if sample rate is unusual

    audio.cava_in = (double *)malloc(audio.cava_buffer_size * sizeof(double));
    memset(audio.cava_in, 0, sizeof(double) * audio.cava_buffer_size);

    audio.threadparams = 0; // most input threads don't adjust the parameters
    audio.terminate = 0;

    pthread_t p_thread;
    int timeout_counter = 0;
    int total_bar_height = 0;

    struct timespec timeout_timer = {.tv_sec = 0, .tv_nsec = 1000000};
    int thr_id;

    pthread_mutex_init(&audio.lock, NULL);

    audio.format = 16;
    audio.rate = 44100;
    getPulseDefaultSink((void *)&audio);
    thr_id = pthread_create(&p_thread, NULL, input_pulse, (void *)&audio);

    return 0;
}
